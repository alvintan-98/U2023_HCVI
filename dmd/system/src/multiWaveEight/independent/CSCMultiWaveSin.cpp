#include "CSCMultiWaveSin.h"
#include <cmath>

#include "CInstrumentType.h"	// for CSCException
#include <set>
#include <vector>
#include <map>

using namespace CSC::DMD;
using namespace multiwave::extended;

/**
 * value validation constructor
 *
 */
 
CSCMultiWaveSineWave::validSineWave::validSineWave() : abstractValid()
{
}

/**
 * value validation destructor
 *
 */

CSCMultiWaveSineWave::validSineWave::~validSineWave()
{
}

/**
 * if a value is read a check against init is done
 *
 */

void CSCMultiWaveSineWave::validSineWave::valueRead()
{
	if( getInitCount() == 0)
	{
		std::ostringstream message;
		message << "Illegal read from a not initilizied value = " << getParameter() << std::ends;
			
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
}

/**
 * at write no check is performed
 *
 */

void CSCMultiWaveSineWave::validSineWave::valueWrite()
{
}


/////  SineWave /////

/** 
******************************************************************************

@brief SineWave
      
@param CSCMultiWaveType* ptr, const std::string& name

@return
      
*****************************************************************************/ 

CSCMultiWaveSineWave::CSCMultiWaveSineWave(const std::string& name) : CSCMultiWaveRipples(name) 
{
	m_path		= multiwave::extended::valid<CSC::DMD::CSCSignalPath,CSCMultiWaveSineWave::validSineWave>("'CSCMultiWaveSineWave Path'");
	m_inc 		= multiwave::extended::valid<unsigned int,CSCMultiWaveSineWave::validSineWave>("'CSCMultiWaveSineWave Increment'");
	m_offset	= multiwave::extended::valid<unsigned int,CSCMultiWaveSineWave::validSineWave>("'CSCMultiWaveSineWave Offset'");
	m_loop		= multiwave::extended::valid<double,CSCMultiWaveSineWave::validSineWave>("'CSCMultiWaveSineWave Loop'");
	m_amplitude	= multiwave::extended::valid<double,CSCMultiWaveSineWave::validSineWave>("'CSCMultiWaveSineWave Amplitude'");
	
	setPhaseOffset(0.0);
	setIncrement(1);
	setLoop(1.0);
}

const char *CSCMultiWaveSineWave::getIdentifyName()
{
	return "CSCMultiWaveSineWave";
}

std::vector< std::string > CSCMultiWaveSineWave::getAttributes()
{
	std::vector< std::string > attributeNames;
	
	attributeNames.push_back("Path");		
	attributeNames.push_back("Increment");
	attributeNames.push_back("Offset");
	attributeNames.push_back("Loop");	
	attributeNames.push_back("Amplitude");
	
	return attributeNames;
}

void CSCMultiWaveSineWave::setAttributeValue(const std::string &attribute,const std::string &value)
{
	std::istringstream i(value);
	
	if(attribute == "Path")
	{
		if(value == "LOW_FREQUENCY")
		{
			setPath( LOW_FREQUENCY );
		}
		else if(value == "HIGH_FREQUENCY")
		{
			setPath( HIGH_FREQUENCY );
		}
		else
		{
		}
	}
	else if(attribute == "Increment")
	{
		unsigned int increment;
		i >> increment;
		setIncrement(increment);
	}
	else if(attribute == "Offset")
	{
		unsigned int offset;
		i >> offset;
		setOffset(offset);
	}
	else if(attribute == "Loop")
	{
		double loop;
		i >> loop;
		setLoop(loop);
	}
	else if(attribute == "Amplitude")
	{
		double amplitude;
		i >> amplitude;
		setAmplitude(amplitude);
	}
	else
	{
	}
}

std::string CSCMultiWaveSineWave::getAttributeValue(const std::string &attribute)
{
	std::ostringstream o;

	if(attribute == "Path")
	{
		switch( getPath() )
		{
			case LOW_FREQUENCY	: o << "LOW_FREQUENCY"; 	break;
			case HIGH_FREQUENCY	: o << "HIGH_FREQUENCY"; 	break;
			default				: o << "UNKNOWN"; 			break;
		};
		
	}
	else if(attribute == "Increment")
	{
		o << getIncrement();
	}
	else if(attribute == "Offset")
	{
		o << getOffset();
	}
	else if(attribute == "Loop")
	{
		o << getLoop();
	}
	else if(attribute == "Amplitude")
	{
		o << getAmplitude();
	}
	else
	{
	}
	
	return o.str();
}

/** 
******************************************************************************

@brief setPath
      
@param multiwave::SignalPath_t path

@return
      
*****************************************************************************/ 

void CSCMultiWaveSineWave::setPath(CSC::DMD::CSCSignalPath path)
{
	if(path != CSC::DMD::LOW_FREQUENCY && path != CSC::DMD::HIGH_FREQUENCY)
	{
		std::ostringstream message;

		message << "CSCMultiWaveArbitraryWave::setPath: Wrong path (not SIGPATH_LF/SIGPATH_HF)!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	m_path = path;
}

/** 
******************************************************************************

@brief setPhaseOffset
      
@param double offset

@return
      
*****************************************************************************/

void CSCMultiWaveSineWave::setPhaseOffset(double offset)
{
	double rOffset = ((1024.0 / (2.0 * M_PI)) * offset);
	setOffset(static_cast<unsigned int>( rOffset ));
}

/** 
******************************************************************************

@brief setOffset
      
@param unsigned int offset

@return
      
*****************************************************************************/

void CSCMultiWaveSineWave::setOffset(unsigned int offset)
{
	m_offset = offset;
}

/** 
******************************************************************************

@brief setIncrement
      
@param unsigned int inc

@return 
      
*****************************************************************************/

void CSCMultiWaveSineWave::setIncrement(unsigned int inc)
{
	m_inc = inc;
}

/** 
******************************************************************************

@brief setLoop
      
@param double loop

@return
      
*****************************************************************************/

void CSCMultiWaveSineWave::setLoop(double loop)
{
	if(loop < 0.0)
	{
		std::ostringstream message;

		message << "CSCMultiWaveSineWave::setLoop: Only positive values allowed!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	m_loop = loop;
}
/** 
******************************************************************************

@brief setAmplitude
      
@param double amplitude

@return
      
*****************************************************************************/

void CSCMultiWaveSineWave::setAmplitude(double amplitude)
{
	m_amplitude = std::abs(amplitude);		// C++ std::abs can hande double (like fabs)
}

/** 
******************************************************************************

@brief getAmplitude
      
@param 

@return amplitude
      
*****************************************************************************/

double CSCMultiWaveSineWave::getAmplitude()
{
	return m_amplitude;
}

/** 
******************************************************************************

@brief getPath
      
@param 

@return SignalPath_t
      
*****************************************************************************/

CSC::DMD::CSCSignalPath CSCMultiWaveSineWave::getPath()
{
	return m_path;
}

/** 
******************************************************************************

@brief getOffset
      
@param 

@return offset
      
*****************************************************************************/

unsigned int CSCMultiWaveSineWave::getOffset()
{
	return m_offset;
}

/** 
******************************************************************************

@brief getIncrement
      
@param 

@return increment
      
*****************************************************************************/

unsigned int CSCMultiWaveSineWave::getIncrement()
{
	return m_inc;
}


/** 
******************************************************************************

@brief getLoop
      
@param 

@return loop
      
*****************************************************************************/

double CSCMultiWaveSineWave::getLoop()
{
	return m_loop;
}

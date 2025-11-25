#include "CSCMultiWaveArbitrary.h"
#include <cmath>
#include "DspWaveform.h"

#include "CInstrumentType.h"	// for CSCException
#include <set>
#include <vector>
#include <map>

using namespace CSC::DMD;

/**
 * value validation constructor
 *
 */

CSCMultiWaveArbitraryWave::validArbitraryWave::validArbitraryWave() : abstractValid()
{
}

/**
 * value validation destructor
 *
 */

CSCMultiWaveArbitraryWave::validArbitraryWave::~validArbitraryWave()
{
}

/**
 * if a value is read a check against init is done
 *
 */

void CSCMultiWaveArbitraryWave::validArbitraryWave::valueRead()
{
	if( getInitCount() == 0)
	{
		std::ostringstream message;
		message << "CSCMultiWaveArbitraryWave: Illegal read from a not initilizied value = '" << getParameter() << "'" << std::ends;
			
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
}

const char *CSCMultiWaveArbitraryWave::getIdentifyName()
{
	return "CSCMultiWaveArbitraryWave";
}

/**
 * at write no check is performed
 *
 */

void CSCMultiWaveArbitraryWave::validArbitraryWave::valueWrite()
{
}

std::vector< std::string > CSCMultiWaveArbitraryWave::getAttributes()
{
	std::vector< std::string > attributeNames;
	
	attributeNames.push_back("DspWaveform");	
	attributeNames.push_back("Path");		
	attributeNames.push_back("Length");	
	attributeNames.push_back("Increment");
	attributeNames.push_back("Offset");
	attributeNames.push_back("Loop");	
	attributeNames.push_back("Amplitude");
	attributeNames.push_back("Range");
	attributeNames.push_back("Segment Count");
	
	return attributeNames;
}

void CSCMultiWaveArbitraryWave::setAttributeValue(const std::string &attribute,const std::string &value)
{
	std::istringstream i(value);
	
	if(attribute == "DspWaveform")
	{
		DspWaveform *dspWaveform = NULL;
		
		try
		{
			dspWaveform = getDspWaveform();
			
			// there is a dspwaveform, free the datas
			dspWaveform->free();
		}
		catch(CSCErrorException &e)
		{
			// not init, so we create a new	
			dspWaveform = new DspWaveform();
		}
		CSCException::clearException();
		
		std::vector< double > dataVector;
		
		while(i.eof() == false)
		{
			double dData;
			i >> dData;
			dataVector.push_back(dData);	
		}
		
		unsigned int length = dataVector.size();
		
		dspWaveform->create( length, DspWaveform::wftRRect , dspWaveform->getName() );
		
		for(unsigned int n = 0; n < length; n++)
		{
			dspWaveform->getDoubleDataPtr()[n] = dataVector[n];
		}
		
		setDspWaveform( dspWaveform );
	}	
	else if(attribute == "Path")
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
	else if(attribute == "Length")
	{
		unsigned int length;
		i >> length;
		setLength(length);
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
	else if(attribute == "Range")
	{
		double range;
		i >> range;
		setRange(range);
	}
	else if(attribute == "Segment Count")
	{
		unsigned int segmentCount;
		i >> segmentCount;
		setSegmentCount(segmentCount);
	}
	else
	{
	}
}

std::string CSCMultiWaveArbitraryWave::getAttributeValue(const std::string &attribute)
{
	std::ostringstream o;

	if(attribute == "DspWaveform")
	{
		DspWaveform *dspWaveform = getDspWaveform();
		if(dspWaveform)
		{
			double *doubleData = dspWaveform->getDoubleDataPtr();
			if(doubleData)
			{
				for(int i =0; i < dspWaveform->getElementCount(); i++)
				{
					o << doubleData[i] << " ";
				}
			}
		}
	}	
	else if(attribute == "Path")
	{
		switch( getPath() )
		{
			case LOW_FREQUENCY	: o << "LOW_FREQUENCY"; 	break;
			case HIGH_FREQUENCY	: o << "HIGH_FREQUENCY"; 	break;
			default				: o << "UNKNOWN"; 			break;
		};
		
	}
	else if(attribute == "Length")
	{
		o << getLength();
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
	else if(attribute == "Range")
	{
		o << getRange();
	}
	else if(attribute == "Segment Count")
	{
		o << getSegmentCount();
	}
	else
	{
	}
	
	return o.str();
}
/////  ArbitraryWave /////

/** 
******************************************************************************

@brief ArbitraryWave
      
@param CSCMultiWaveType* ptr, const std::string& name

@return
      
*****************************************************************************/ 

CSCMultiWaveArbitraryWave::CSCMultiWaveArbitraryWave(const std::string& name) : CSCMultiWaveRipples(name)
{
	m_dspwaveform	= multiwave::extended::valid<DspWaveform*,CSCMultiWaveArbitraryWave::validArbitraryWave>("DspWaveform");	
	m_path			= multiwave::extended::valid<CSC::DMD::CSCSignalPath,CSCMultiWaveArbitraryWave::validArbitraryWave>("Path");		
	m_length		= multiwave::extended::valid<unsigned int,CSCMultiWaveArbitraryWave::validArbitraryWave>("Length");	
	m_inc			= multiwave::extended::valid<unsigned int,CSCMultiWaveArbitraryWave::validArbitraryWave> ("Increment");
	m_offset		= multiwave::extended::valid<unsigned int,CSCMultiWaveArbitraryWave::validArbitraryWave>("Offset");
	m_loop			= multiwave::extended::valid<double,CSCMultiWaveArbitraryWave::validArbitraryWave>("Loop");	
	m_amplitude		= multiwave::extended::valid<double,CSCMultiWaveArbitraryWave::validArbitraryWave>("Amplitude");
	m_range			= multiwave::extended::valid<double,CSCMultiWaveArbitraryWave::validArbitraryWave>("Range");
	m_segmentCount	= multiwave::extended::valid<unsigned int,CSCMultiWaveArbitraryWave::validArbitraryWave>("Segment Count");	
	
	m_inc			= 1;
	m_segmentCount	= 1;
	m_offset		= 0;
	m_loop			= 1.0;  
	m_amplitude		= 1.0;
	
}

/** 
******************************************************************************

@brief setDspWaveform
      
@param DspWaveform *dspwaveform

@return
      
*****************************************************************************/ 

void CSCMultiWaveArbitraryWave::setDspWaveform(DspWaveform *dspwaveform)
{
    m_dspwaveform = dspwaveform;
	
}

/**
 * set range
 *
 * @param range range
 *
 */

void CSCMultiWaveArbitraryWave::setRange(double range)
{
	m_range = range;
}

/**
 * return range
 *
 * @retrun range
 *
 */

double CSCMultiWaveArbitraryWave::getRange()
{
	return m_range;
}

/**
 * setSegmentCount
 *
 * @param segmentCount segmentCount
 *
 */
 
void CSCMultiWaveArbitraryWave::setSegmentCount(unsigned int segmentCount)
{
	m_segmentCount = segmentCount;
}

/**
 * return getSegmentCount
 *
 * @retrun segmentCount
 *
 */

unsigned int CSCMultiWaveArbitraryWave::getSegmentCount()
{
	return m_segmentCount;
}

/** 
******************************************************************************

@brief setIncrement
      
@param unsigned int inc

@return
      
*****************************************************************************/ 

void CSCMultiWaveArbitraryWave::setIncrement(unsigned int inc)
{
	m_inc = inc;
}

/** 
******************************************************************************

@brief setOffset
      
@param unsigned int offset

@return
      
*****************************************************************************/ 

void CSCMultiWaveArbitraryWave::setOffset(unsigned int offset)
{
	m_offset = offset;
}

/** 
******************************************************************************

@brief getIncrement
      
@param 

@return increment
      
*****************************************************************************/ 

unsigned int CSCMultiWaveArbitraryWave::getIncrement()
{
	return m_inc;
}

/** 
******************************************************************************

@brief setLoop
      
@param 

@return
      
*****************************************************************************/ 

void CSCMultiWaveArbitraryWave::setLoop(double loop)
{
	if(loop < 0.0)
	{
		std::ostringstream message;

		message << "CSCMultiWaveArbitraryWave::setLoop: Only positive values allowed!";
		
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	m_loop = loop;
}

/** 
******************************************************************************

@brief getLoop
      
@param 

@return loop
      
*****************************************************************************/ 

double CSCMultiWaveArbitraryWave::getLoop()
{
	return m_loop;
}

/** 
******************************************************************************

@brief getOffset
      
@param 

@return offset
      
*****************************************************************************/ 

unsigned int CSCMultiWaveArbitraryWave::getOffset()
{
	return m_offset;
}

/** 
******************************************************************************

@brief getPath
      
@param 

@return SignalPath_t
      
*****************************************************************************/ 

CSC::DMD::CSCSignalPath  CSCMultiWaveArbitraryWave::getPath()
{
	return m_path;
}

/** 
******************************************************************************

@brief getDspWaveform
      
@param 

@return DspWaveform
      
*****************************************************************************/ 

DspWaveform *CSCMultiWaveArbitraryWave::getDspWaveform()
{
	return m_dspwaveform;
}

/** 
******************************************************************************

@brief setLength
      
@param unsigned int length

@return 
      
*****************************************************************************/ 

void CSCMultiWaveArbitraryWave::setLength(unsigned int length)
{
	m_length = length;
}

/** 
******************************************************************************

@brief getLength
      
@param

@return length 
      
*****************************************************************************/ 

unsigned int CSCMultiWaveArbitraryWave::getLength()
{
	return m_length;
}

/** 
******************************************************************************

@brief setPath
      
@param multiwave::SignalPath_t path

@return 
      
*****************************************************************************/ 

void CSCMultiWaveArbitraryWave::setPath(CSC::DMD::CSCSignalPath path)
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

@brief setAmplitude
      
@paramdouble amplitude

@return 
      
*****************************************************************************/ 

void CSCMultiWaveArbitraryWave::setAmplitude(double amplitude)
{
	m_amplitude = amplitude;
}

/** 
******************************************************************************

@brief getAmplitude
      
@param double 

@return amplitude
      
*****************************************************************************/ 

double CSCMultiWaveArbitraryWave::getAmplitude()
{
	return m_amplitude;
}

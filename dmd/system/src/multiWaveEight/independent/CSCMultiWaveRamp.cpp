#include "CSCMultiWaveRamp.h"
#include <cmath>

#include "CInstrumentType.h"	// for CSCException
#include <set>
#include <vector>
#include <map>

using namespace CSC::DMD;

/**
 * value validation constructor
 *
 */

CSCMultiWaveRampWave::validRampWave::validRampWave() : abstractValid()
{
}

/**
 * value validation destructor
 *
 */


CSCMultiWaveRampWave::validRampWave::~validRampWave()
{
}

/**
 * if a value is read a check against init is done
 *
 */

void CSCMultiWaveRampWave::validRampWave::valueRead()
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

void CSCMultiWaveRampWave::validRampWave::valueWrite()
{
}

 /////  RampWave /////

/** 
******************************************************************************

@brief RampWave
      
@param CSCMultiWaveType* ptr, const std::string& name

@return
      
*****************************************************************************/ 
 
CSCMultiWaveRampWave::CSCMultiWaveRampWave(const std::string& name) : CSCMultiWaveRipples(name)
{	
	m_path			= multiwave::extended::valid<CSC::DMD::CSCSignalPath,CSCMultiWaveRampWave::validRampWave>("'CSCMultiWaveRampWave Path'");	
	m_direction		= multiwave::extended::valid<rampDirection_t,CSCMultiWaveRampWave::validRampWave>("'CSCMultiWaveRampWave Direction'");	
	m_loop			= multiwave::extended::valid<double,CSCMultiWaveRampWave::validRampWave>("'CSCMultiWaveRampWave Loop'");	
	m_min			= multiwave::extended::valid<double,CSCMultiWaveRampWave::validRampWave>("'CSCMultiWaveRampWave Minimum'");	
	m_max			= multiwave::extended::valid<double,CSCMultiWaveRampWave::validRampWave>("'CSCMultiWaveRampWave Maximum'");	
	m_mPos			= multiwave::extended::valid<double,CSCMultiWaveRampWave::validRampWave>("'CSCMultiWaveRampWave Slew Rate Positive'");	
	m_mNeg			= multiwave::extended::valid<double,CSCMultiWaveRampWave::validRampWave>("'CSCMultiWaveRampWave Slew Rate Negative'");	
	m_start			= multiwave::extended::valid<double,CSCMultiWaveRampWave::validRampWave>("'CSCMultiWaveRampWave Offset'");	
}

const char *CSCMultiWaveRampWave::getIdentifyName()
{
	return "CSCMultiWaveRampWave";
}

std::vector< std::string > CSCMultiWaveRampWave::getAttributes()
{
	std::vector< std::string > attributeNames;
	
	attributeNames.push_back("Path");		
	attributeNames.push_back("Increment");
	attributeNames.push_back("Direction");
	attributeNames.push_back("Loop");	
	attributeNames.push_back("Minimum");	
	attributeNames.push_back("Maximum");	
	attributeNames.push_back("Slew rate positive");
	attributeNames.push_back("Slew rate negative");
	attributeNames.push_back("Start offset");
	
	return attributeNames;
}

void CSCMultiWaveRampWave::setAttributeValue(const std::string &attribute,const std::string &value)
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
	else if(attribute == "Direction")
	{
		if(value == "DIRECTION_POSITIVE")
		{
			setStartDirection( DIRECTION_POSITIVE );
		}
		else if(value == "DIRECTION_NEGATIVE")
		{
			setStartDirection( DIRECTION_NEGATIVE );
		}
		else
		{
		}
	}
	else if(attribute == "Loop")
	{
		double loop;
		i >> loop;
		setLoop(loop);
	}
	else if(attribute == "Minimum")
	{
		double minimum;
		i >> minimum;
		setMin(minimum);
	}
	else if(attribute == "Maximum")
	{
		double maximum;
		i >> maximum;
		setMax(maximum);
	}
	else if(attribute == "Slew rate positive")
	{
		double slewRate;
		i >> slewRate;
		setSlewRatePositive(slewRate);
	}
	else if(attribute == "Slew rate negative")
	{
		double slewRate;
		i >> slewRate;
		setSlewRateNegative(slewRate);
	}
	else if(attribute == "Start offset")
	{
		double offset;
		i >> offset;
		setStartOffset(offset);
	}
	else
	{
	}
}

std::string CSCMultiWaveRampWave::getAttributeValue(const std::string &attribute)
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
	else if(attribute == "Direction")
	{
		switch( getStartDirection() )
		{
			case DIRECTION_POSITIVE	: o << "DIRECTION_POSITIVE"; 	break;
			case DIRECTION_NEGATIVE	: o << "DIRECTION_NEGATIVE"; 	break;
			default					: o << "UNKNOWN"; 			break;
		}
	}
	else if(attribute == "Loop")
	{
		o << getLoop();
	}
	else if(attribute == "Minimum")
	{
		o << getMin();
	}
	else if(attribute == "Maximum")
	{
		o << getMax();
	}
	else if(attribute == "Slew rate positive")
	{
		o << getSlewRatePositive();
	}
	else if(attribute == "Slew rate negative")
	{
		o << getSlewRateNegative();
	}
	else if(attribute == "Start offset")
	{
		o << getStartOffset();
	}
	else
	{
	}
	
	return o.str();
}

/**
 * set signal path 
 *
 * @param path signal path
 *
 */

void CSCMultiWaveRampWave::setPath(CSC::DMD::CSCSignalPath path)
{
	if(path != CSC::DMD::LOW_FREQUENCY && path != CSC::DMD::HIGH_FREQUENCY)
	{
		std::ostringstream message;

		message << "CSCMultiWaveRampWave::setPath: Wrong path (not SIGPATH_LF/SIGPATH_HF)!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}

	m_path = path;
}

/**
 * set loop h 
 *
 * @param loop loop count
 *
 */
 
void CSCMultiWaveRampWave::setLoop(double loop)
{
	if(loop < 0.0)
	{
		std::ostringstream message;

		message << "CSCMultiWaveRampWave::setLoop: Only positive values allowed!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}
	
	m_loop = loop;
}

/**
 * set minimum voltage
 *
 * @param minU minimum voltage
 *
 */

void CSCMultiWaveRampWave::setMin(double minU)
{
	m_min = minU;
}

/**
 * set maximum voltage 
 *
 * @param maxU maximum voltage
 *
 */

void CSCMultiWaveRampWave::setMax(double maxU)
{
	m_max = maxU;
}

/**
 * set start direction (+/-)
 *
 * @param direction direction
 *
 */

void CSCMultiWaveRampWave::setStartDirection(rampDirection_t direction)
{
	m_direction = direction;
}

/**
 * set postive slew rate
 *
 * @param pos postive slew rate
 *
 */

void CSCMultiWaveRampWave::setSlewRatePositive(double pos)
{
	if(pos < 0.0)
	{
		std::ostringstream message;

		message << "CSCMultiWaveRampWave::setSlewRatePositive: Only positive values allowed!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
		
		
	}

	m_mPos = pos;
}

/**
 * set negative slew rate
 *
 * @param neg negative slew rate
 *
 */

void CSCMultiWaveRampWave::setSlewRateNegative(double neg)
{
	if(neg < 0.0)
	{
		std::ostringstream message;

		message << "CSCMultiWaveRampWave::setSlewRateNegative: Only positive values allowed!";
	
		CSCErrorMultiWaveException e(message.str());
		e.setFormattedMessage(e.getFormat(), message.str().c_str());

		throw e;
	}


	m_mNeg = neg;
}

/**
 * set start offset
 *
 * @param start start offset
 *
 */

void CSCMultiWaveRampWave::setStartOffset(double start)
{
	m_start = start;
}

/**
 * getPath
 *
 * @return path
 *
 */

CSC::DMD::CSCSignalPath CSCMultiWaveRampWave::getPath()
{
	return m_path;
}

/**
 * getLoop
 *
 * @return loop
 *
 */

double CSCMultiWaveRampWave::getLoop()
{
	return m_loop;
}

/**
 * getMin
 *
 * @return min
 *
 */
			
double CSCMultiWaveRampWave::getMin()
{
	return m_min;
}

/**
 * getMax
 *
 * @return max
 *
 */

double CSCMultiWaveRampWave::getMax()
{
	return m_max;
}

/**
 * getStartDirection
 *
 * @return start direction
 *
 */

CSCMultiWaveRampWave::rampDirection_t CSCMultiWaveRampWave::getStartDirection()
{
	return m_direction;
}

/**
 * getSlewRatePositive
 *
 * @return + slewrate
 *
 */

double CSCMultiWaveRampWave::getSlewRatePositive()
{
	return m_mPos;
}

/**
 * getSlewRateNegative
 *
 * @return - slewrate
 *
 */

double CSCMultiWaveRampWave::getSlewRateNegative()
{
	return m_mNeg;
}

/**
 * getStartOffset
 *
 * @return start offset
 *
 */

double CSCMultiWaveRampWave::getStartOffset()
{
	return m_start;
}

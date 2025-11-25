#include "CSCMultiWaveValidator.h"
#include <string>
#include <stdarg.h>
#include <iostream>
#include <sstream>
#include <typeinfo>
#include <algorithm>

#include <map>
#include <set>
#include <vector>


using namespace multiwave::extended;
using namespace std;

#define COUNT_MASK 0x00ffffff
#define FORBID_BIT 0x01000000

/**
 * constructor
 *
 */

abstractValid::abstractValid()
{
	m_parameter			= NULL;
	m_initForbitData 	= 0;
}

/**
 * destructor
 *
 */

abstractValid::~abstractValid()
{
}

/**
 * retrun parameter string (char*)
 *
 * @return parameter string (char*)
 *
 */

const char *abstractValid::getParameter()
{
	return m_parameter; 
}

/**
 * set Parameter String (default is zero)
 *
 * @param parameter string
 *
 */

void abstractValid::setParameter(const char *parameter)
{
	m_parameter = parameter;
}

/**
 * increment initialize count
 *
 */

void abstractValid::incInitCount()
{
	if((m_initForbitData & COUNT_MASK) != COUNT_MASK)
	{
	 	m_initForbitData ++;
	}
}

/**
 * forbid access (set flag)
 *
 */

void abstractValid::forbid()
{
    m_initForbitData = FORBID_BIT + 1;	// forbid and set count to 1
}

/**
 * retrun true if is forbidden
 *
 * @return true if forbidden
 *
 */

bool abstractValid::isForbidden()
{
	return ((m_initForbitData & FORBID_BIT) != 0)?true:false;
}

/**
 * retrun initialize count
 *
 * @return initialize count
 *
 */

unsigned int abstractValid::getInitCount()
{
	return m_initForbitData & COUNT_MASK;
}

/**
 * abstract for value write
 *
 */

void abstractValid::valueWrite()
{
}

/**
 * abstract for value read
 *
 */

void abstractValid::valueRead()
{
} 

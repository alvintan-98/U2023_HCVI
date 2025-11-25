#include "CSCMultiWaveSingletonManager.h"

using namespace multiwave::extended;

/**
******************************************************************************

@brief singeltonManager

@param 

@return

*****************************************************************************/

singeltonManager::singeltonManager()
{
}

/**
******************************************************************************

@brief ~singeltonManager

@param 

@return

*****************************************************************************/

singeltonManager::~singeltonManager()
{	
	while(m_singeltonAbstractVector.begin() != m_singeltonAbstractVector.end())
	{
		delete *m_singeltonAbstractVector.begin();
	}
}

/**
******************************************************************************

@brief getInstance

@param

@return singeltonManager

*****************************************************************************/

singeltonManager *singeltonManager::getInstance()
{
	static singeltonManager st;
	return &st;
}

/**
******************************************************************************

@brief add

@param singeltonAbstract *s

@return

*****************************************************************************/

void singeltonManager::add(singeltonAbstract *s)
{
	m_singeltonAbstractVector.insert(s);	
}

/**
******************************************************************************

@brief remove

@param singeltonAbstract *s

@return

*****************************************************************************/

void singeltonManager::remove(singeltonAbstract *s)
{
	m_singeltonAbstractVector.erase(s);	
}

/**
******************************************************************************

@brief singeltonAbstract

@param 

@return

*****************************************************************************/

singeltonAbstract::singeltonAbstract()
{
	singeltonManager::getInstance()->add(this);
}  

/**
******************************************************************************

@brief ~singeltonAbstract

@param 

@return

*****************************************************************************/

singeltonAbstract::~singeltonAbstract()
{
	singeltonManager::getInstance()->remove(this);
}  

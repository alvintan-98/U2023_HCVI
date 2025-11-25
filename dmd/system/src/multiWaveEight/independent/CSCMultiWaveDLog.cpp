#include "CSCMultiWaveDLog.h"

using namespace multiwave::extended;

CSCMWDLog::CSCMWDLog_t CSCMWDLog::end;

/**
******************************************************************************

@brief CSCMWDLog

@param 

@return

*****************************************************************************/

CSCMWDLog::CSCMWDLog()
{
	m_content = "MW_LOG: ";
	
	setSeperator(" ");
	setTerminator("");
}

/**
******************************************************************************

@brief ~CSCMWDLog

@param 

@return

*****************************************************************************/

CSCMWDLog::~CSCMWDLog()
{
}

/**
******************************************************************************

@brief setSeperator

@param std::string seperator

@return

*****************************************************************************/

void CSCMWDLog::setSeperator(std::string seperator)
{
	m_seperator = seperator;
}

/**
******************************************************************************

@brief setTerminator

@param std::string terminator

@return

*****************************************************************************/

void CSCMWDLog::setTerminator(std::string terminator)
{
	m_terminator = terminator;
}

/**
******************************************************************************

@brief operator<<

@param bool v

@return &this

*****************************************************************************/

CSCMWDLog& CSCMWDLog::operator<<(bool v)
{
	m_content += (((v == true)?"true":"false") + m_seperator);
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param char v

@return &this

*****************************************************************************/

CSCMWDLog& CSCMWDLog::operator<<(char v)
{
	m_content += v;
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param short v

@return &this

*****************************************************************************/

CSCMWDLog& CSCMWDLog::operator<<(short v)
{
	m_content += (x2o<short>::c(v) + m_seperator);
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param int v

@return &this

*****************************************************************************/

CSCMWDLog& CSCMWDLog::operator<<(int v)
{
	m_content += (x2o<int>::c(v)  + m_seperator);
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param long v

@return &this

*****************************************************************************/

CSCMWDLog& CSCMWDLog::operator<<(long v)
{
	m_content += (x2o<long>::c(v)  + m_seperator);
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param unsigned char v

@return &this

*****************************************************************************/

CSCMWDLog& CSCMWDLog::operator<<(unsigned char v)
{
	m_content += v;
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param unsigned short v

@return &this

*****************************************************************************/

CSCMWDLog& CSCMWDLog::operator<<(unsigned short v)
{
	m_content += (x2o<unsigned short>::c(v)  + m_seperator);
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param unsigned int v

@return &this

*****************************************************************************/

CSCMWDLog& CSCMWDLog::operator<<(unsigned int v)
{
	m_content += (x2o<unsigned int>::c(v)  + m_seperator);
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param unsigned long v

@return &this

*****************************************************************************/

CSCMWDLog& CSCMWDLog::operator<<(unsigned long v)
{
	m_content += (x2o<unsigned long>::c(v)  + m_seperator);
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param double v

@return &this

*****************************************************************************/

CSCMWDLog& CSCMWDLog::operator<<(double v)
{
	m_content += (x2o<double>::c(v)  + m_seperator);
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param long double v

@return &this

*****************************************************************************/

CSCMWDLog& CSCMWDLog::operator<<(long double v)
{
	m_content += (x2o<long double>::c(v)  + m_seperator);
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param const char *v

@return &this

*****************************************************************************/

CSCMWDLog& CSCMWDLog::operator<<(const char *v)
{
	if(v)
    {
		m_content += v;
	}
	else
	{
		m_content += "(EMPTY)";
	}
	
	m_content += " ";
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param string v

@return &this

*****************************************************************************/

CSCMWDLog& CSCMWDLog::operator<<(std::string v)
{
	m_content += v;
	m_content += " ";
	return *this;
}                                    

/**
******************************************************************************

@brief operator<<

@param void *v

@return &this

*****************************************************************************/

CSCMWDLog& CSCMWDLog::operator<<(void *v)
{
	char tmp[16];
	
	sprintf(tmp,"$%p",v);
	
	m_content += tmp;
	m_content += m_seperator;
	
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param CSCMWDLog_t&

@return &this

*****************************************************************************/

CSCMWDLog& CSCMWDLog::operator<<(CSCMWDLog_t&)
{
	m_content.resize(m_content.length() - 1);
	
	m_content += m_terminator;
	//std::cout << m_content << std::endl;
	printf("%s\n",m_content.c_str());
	
	m_content = ""; 	// clear
	
	return *this;
}

//-----------------------------------------------------------------------------------------------------
//----------------------------------------------- dummy -----------------------------------------------
//-----------------------------------------------------------------------------------------------------

/**
******************************************************************************

@brief CSCMWDlogDummy

@param 

@return 

*****************************************************************************/

CSCMWDlogDummy::CSCMWDlogDummy()
{
}

/**
******************************************************************************

@brief ~CSCMWDlogDummy

@param 

@return 

*****************************************************************************/

CSCMWDlogDummy::~CSCMWDlogDummy()
{
}

/**
******************************************************************************

@brief setSeperator

@param std::string seperator

@return 

*****************************************************************************/

void CSCMWDlogDummy::setSeperator(std::string )
{
}

/**
******************************************************************************

@brief setTerminator

@param std::string terminator

return 

*****************************************************************************/

void CSCMWDlogDummy::setTerminator(std::string )
{
}

/**
******************************************************************************

@brief operator<<

@param bool v

return &this

*****************************************************************************/

CSCMWDlogDummy& CSCMWDlogDummy::operator<<(bool )
{
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param char v

return &this

*****************************************************************************/

CSCMWDlogDummy& CSCMWDlogDummy::operator<<(char )
{
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param short v

return &this

*****************************************************************************/

CSCMWDlogDummy& CSCMWDlogDummy::operator<<(short )
{
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param int v

@return &this

*****************************************************************************/

CSCMWDlogDummy& CSCMWDlogDummy::operator<<(int )
{
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param (long v

@return &this

*****************************************************************************/

CSCMWDlogDummy& CSCMWDlogDummy::operator<<(long)
{
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param unsigned char v

@return &this

*****************************************************************************/

CSCMWDlogDummy& CSCMWDlogDummy::operator<<(unsigned char )
{
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param unsigned short v

@return &this

*****************************************************************************/

CSCMWDlogDummy& CSCMWDlogDummy::operator<<(unsigned short )
{
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param unsigned int v

@return &this

*****************************************************************************/

CSCMWDlogDummy& CSCMWDlogDummy::operator<<(unsigned int )
{
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param unsigned long v

@return &this

*****************************************************************************/

CSCMWDlogDummy& CSCMWDlogDummy::operator<<(unsigned long)
{
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param const char *v

@return &this

*****************************************************************************/

CSCMWDlogDummy& CSCMWDlogDummy::operator<<(const char *)
{
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param string v

@return &this

*****************************************************************************/

CSCMWDlogDummy& CSCMWDlogDummy::operator<<(std::string v)
{
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param void *v

@return &this

*****************************************************************************/

CSCMWDlogDummy& CSCMWDlogDummy::operator<<(void *)
{
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param double v

@return &this

*****************************************************************************/

CSCMWDlogDummy& CSCMWDlogDummy::operator<<(double )
{
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param long double v

@return &this

*****************************************************************************/

CSCMWDlogDummy& CSCMWDlogDummy::operator<<(long double )
{
	return *this;
}

/**
******************************************************************************

@brief operator<<

@param CSCMWDLog_t&

@return &this

*****************************************************************************/

CSCMWDlogDummy& CSCMWDlogDummy::operator<<(CSCMWDLog_t&)
{
	return *this;
}  

/**
******************************************************************************

@brief operator<<

@param CSCMWDLog_t&

@return &this

*****************************************************************************/

//-----------------------------------------------------------------------------------------------------
//--------------------------------------------- manager -----------------------------------------------
//-----------------------------------------------------------------------------------------------------

CSCMWDLogManager *CSCMWDLogManager::m_instance = 0l;

/**
******************************************************************************

@brief CSCMWDLogManager

@param 

@return

*****************************************************************************/

CSCMWDLogManager::CSCMWDLogManager() : singeltonAbstract()
{
	m_instance 	= this;
	m_dlog		= NULL;
	
	forbid();
}

/**
******************************************************************************

@brief ~CSCMWDLogManager

@param 

@return

*****************************************************************************/

CSCMWDLogManager::~CSCMWDLogManager()
{
	m_instance = NULL;
	
	delete m_dlog;
}

/**
******************************************************************************

@brief getInstance

@param

@return CSCMWDLogManager

*****************************************************************************/

CSCMWDLogManager *CSCMWDLogManager::getInstance()
{
	if(!m_instance)
		new CSCMWDLogManager();

	return m_instance;
}

/**
******************************************************************************

@brief forbid

@param

@return

*****************************************************************************/

void CSCMWDLogManager::forbid()
{
	if(m_dlog)
		delete m_dlog;
		
	m_permit = false;
		
	m_dlog = new CSCMWDlogDummy();
}

/**
******************************************************************************

@brief permit

@param

@return

*****************************************************************************/

void CSCMWDLogManager::permit()
{
	if(m_dlog)
		delete m_dlog;
		
	m_permit = true;
		
	m_dlog = new CSCMWDLog();
}

/**
******************************************************************************

@brief dlog

@param

@return CSCMWDLog

*****************************************************************************/

CSCMWDLog *CSCMWDLogManager::dlog()
{
	return m_dlog;
}

/**
 * return true if dlog is permit
 *
 * @return true if dlog is permit 
 *
 */

bool CSCMWDLogManager::isPermit()
{
	return m_permit;
}

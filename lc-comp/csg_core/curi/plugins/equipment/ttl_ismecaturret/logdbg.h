#include <sys/types.h>
#include <sys/stat.h>
#include <assert.h>
#include <sys/timeb.h>

#include "iostream"
#include <string>

const char* g_szEndline = "\n";

class LocalOutput
{
public:
	LocalOutput ();
	virtual ~LocalOutput();

	virtual bool Init(const char* szData);
	virtual bool IsOk();
	virtual LocalOutput& operator<<(std::string); 
	virtual LocalOutput& operator<<(int);
	virtual LocalOutput& operator<<(int*);
	virtual void Flush();

	virtual const char* GenerateOutpItemID(const char* szData = 0);

//	static LocalOutput& Get();

	// Enable(false) would stop doing output. Can be used for stoppomg outputs from other threads when main app is closed
	void Enable(bool bEnable) { m_bEnabled = bEnable; }
	bool IsEnabled() { return m_bEnabled; }

protected:
	virtual const char* GetIntValue(int value);
	virtual const char* GetTimeStamp(const char* szFormat = 0);

public:
	static int* endl;
	static int* hex;
	static int* dec;
	static int* flush;

protected:
//	static LocalOutput*  m_pThis;
	void*				 m_currIntFormat;
	bool                 m_bEnabled;  // Initially is true
};

#pragma warning ( disable : 4996)

//LocalOutput*  LocalOutput::m_pThis = NULL;
//bool          LocalOutput::m_bDefaultSupplied = false;
int*			LocalOutput::endl = (int*)90001;
int*			LocalOutput::hex  = (int*)90002;
int*			LocalOutput::dec  = (int*)90003;
int*			LocalOutput::flush  = (int*)90004;

/*
LocalOutput& LocalOutput::Get()
{
	static LocalOutput aDefaultObject;

	if(m_pThis)
		return (*m_pThis);

	return aDefaultObject;
}
*/

LocalOutput::LocalOutput()
	: m_bEnabled(true)
{
	m_currIntFormat = LocalOutput::dec;
//	if(m_pThis == NULL)
//		m_pThis = this;
}
	
LocalOutput::~LocalOutput()
{
//	if(m_pThis == this)
//		m_pThis = NULL;
}


LocalOutput& LocalOutput::operator<<(std::string strVal)
{
	if(m_bEnabled)
		std::cout << strVal;

	return *this;
}


LocalOutput& LocalOutput::operator<<(int iVal)
{
	if(m_bEnabled)
		std::cout << GetIntValue(iVal);

	return *this;
}


LocalOutput& LocalOutput::operator<<(int* special)
{
	if(m_bEnabled)
	{
		if(special == LocalOutput::endl)
		{
			std::cout << std::endl;
			//Flush();
		}
		else if(special == LocalOutput::hex   ||   special == LocalOutput::dec)
		{
			m_currIntFormat = special;
		}
		else if(special == LocalOutput::flush)
		{
			Flush();
		}
	}

	return *this;
}


void LocalOutput::Flush()
{
	if(m_bEnabled)
		std::cout << std::flush;
}


const char* LocalOutput::GetIntValue(int iVal)
{
	static char buffer[100];

	if(m_currIntFormat == LocalOutput::hex)
		sprintf(buffer, "0x%x", iVal);
	else
		sprintf(buffer, "%d", iVal);

	return buffer;
}

bool LocalOutput::Init(const char* szData)
{
	return true;
}

bool LocalOutput::IsOk()
{
	return true;
}


const char* LocalOutput::GenerateOutpItemID(const char* szFormat)
{
	static int counter = 0;
	static char buf[256];

	sprintf(buf, "%7d.  %s",  ++counter, GetTimeStamp(szFormat)); 

	return buf; 
}


const char* LocalOutput::GetTimeStamp(const char* szFormat)
{
	static char buf[256];

	static _timeb tmb;

	_ftime(&tmb);
	sprintf(buf, "%02d:%02d.%03d",  (tmb.time / 60) % 60,   tmb.time % 60,   tmb.millitm ); 

	return buf; 
}



class CLogToFile : public LocalOutput
{
	FILE*               m_fLog;
//	static CLogToFile*  m_pThis;

public:
//	CLogToFile(bool bLocalOnly = false) : m_fLog(NULL)
	CLogToFile() : m_fLog(NULL)
	{  
//		if(m_pThis == NULL  &&  !bLocalOnly)
//			m_pThis = this;
	}

	~CLogToFile() 
	{  
		if(m_fLog) 
			fclose(m_fLog); 

//		if(this == m_pThis)
//			m_pThis = NULL;
	}

	virtual bool Init(const char* szData);
	virtual bool IsOk();
	virtual LocalOutput& operator<<(std::string); 
	virtual LocalOutput& operator<<(int);
	virtual LocalOutput& operator<<(int*);
	virtual void Flush();


	bool LocalOpen(const char* szFileName)
	{
		m_fLog = fopen(szFileName, "w+");

		return (m_fLog != NULL);
	}

	void LocalWrite(const char* szOutText, bool bFlushImmediately = true)
	{
		if(m_fLog)
		{
			fwrite(szOutText,  strlen(szOutText), 1, m_fLog);
			if(bFlushImmediately)
				fflush(m_fLog);
		}
	}

/*	
	static bool Open(const char* szFileName)
	{
		if(NULL == m_pThis)
		{
			CLogToFile* p = new CLogToFile(false);

			if(NULL == m_pThis)
				return false;
		}
		
		return m_pThis->LocalOpen(szFileName);
	}

	static void Write(const char* szOutText, bool bFlushImmediately = true)
	{
		if(NULL != m_pThis)
			m_pThis->LocalWrite(szOutText, bFlushImmediately);
	}
*/
//	static const char* CLogToFile::GetTimeStamp(const char* szFormat = 0);
};


// CLogToFile* CLogToFile::m_pThis = NULL;

bool CLogToFile::Init(const char* szData)
{
	if(szData == 0  ||  *szData == '\0')
	{
		m_bEnabled = false;
		return false;
	}

	return LocalOpen(szData);
}


bool CLogToFile::IsOk()
{
	return (m_fLog != 0);
}


LocalOutput& CLogToFile::operator<<(std::string strVal)
{
	if(m_bEnabled)
		LocalWrite(strVal.c_str(), false);

	return *this;
}


LocalOutput& CLogToFile::operator<<(int iVal)
{
	if(m_bEnabled)
		LocalWrite(GetIntValue(iVal), false);

	return *this;
}


LocalOutput& CLogToFile::operator<<(int* special)
{
	if(m_bEnabled)
	{
		if(special == LocalOutput::endl)
		{
			LocalWrite(g_szEndline);
			Flush();
		}
		else if(special == LocalOutput::hex   ||   special == LocalOutput::dec)
		{
			m_currIntFormat = special;
		}
		else if(special == LocalOutput::flush)
		{
			Flush();
		}
	}

	return *this;
}


void CLogToFile::Flush()
{
	if(m_bEnabled  &&  m_fLog)
	{
		fflush(m_fLog);
	}
}


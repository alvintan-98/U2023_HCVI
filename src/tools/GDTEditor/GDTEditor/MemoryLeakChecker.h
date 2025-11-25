#pragma once

#define MEMORY_LEAK_CHECKER

#ifdef OLD_DEBUG

#ifdef MEMORY_LEAK_CHECKER

//#define STREAM_FILE

#ifdef STREAM_FILE
#else
#endif

typedef std::map<void*, std::string> AllocDataContType;
typedef AllocDataContType::iterator AllocDataContIterType;
typedef AllocDataContType::const_iterator AllocDataContConstIterType;

class LogsOutputter
{
public:
	LogsOutputter();

	~LogsOutputter();

	static void* CombineLogForNew( void *a_pPointer, char *a_strFileName = NULL, unsigned int a_iLine = 0 );

	static void CombineLogForDelete( void *a_pPointer );

	static void PrintAllocationData();

protected:
#ifdef STREAM_FILE
	static std::ofstream m_LogFile;
#else
	static FILE *m_pFileDescr;
#endif

	static AllocDataContType m_AllocDataCont;
};

#define LogNew( Val ) LogsOutputter::CombineLogForNew( new Val, __FILE__, __LINE__ )
#define LogDelete( Val ) LogsOutputter::CombineLogForDelete( Val ); delete Val;
#define LogDeleteArray( Val ) LogsOutputter::CombineLogForDelete( Val ); delete[] Val;

#else

#define LogNew( Val ) new Val;
#define LogDelete( Val ) delete Val;
#define LogDeleteArray( Val ) delete[] Val;

#endif // MEMORY_LEAK_CHECKER

#else

#define LogNew( Val ) new Val;
#define LogDelete( Val ) delete Val;
#define LogDeleteArray( Val ) delete[] Val;

#endif // OLD_DEBUG

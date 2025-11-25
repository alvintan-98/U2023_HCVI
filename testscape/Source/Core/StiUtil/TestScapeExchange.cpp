/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//---------------------------------------------------------------------------
// TestScape Data Exchange 
// 
//---------------------------------------------------------------------------
#include "StdAfx.h"
#include "TestScapeExchange.h"
#include "CAccount.h"
#include "StiException.h"

static StiExchangeData nullData = 
{
	0, STI_EXCHANGE_CURRENT_VERSION, 0, 0, STI_ACCOUNT_ERROR, ""
};

static CString SharedNotFound = "Process is not connected to shared memory.";


bool StiExchange::IsProcessValid ( unsigned short process )
{
	bool error = false;

	if ( process == STI_EXCHANGE_READONLY_ID )
		return true;

	for ( unsigned short i = 1; i <= STI_EXCHANGE_MAX_ID; i <<= 1 )
		if ( process & i )
		{
			if ( !error )
				error = true;		// We have valid id
			else
			{
				error = false;		// We have at lease two "valid" ids
				return error;
			}
		}

	return error;
}

unsigned short StiExchange::Connect ( unsigned short process )
{
	if (!IsProcessValid (process) )
		return STI_EXCHANGE_ERROR_INVALIDID;

	if (exchange)
		return STI_EXCHANGE_ERROR_CONNECTED;

	shmHandle  = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, 1, STI_EXCHANGE_MEMORY_ID);
	
	DWORD winError = GetLastError();

	if (shmHandle == NULL)
		return STI_EXCHANGE_ERROR_SMEMORY;
	
	if ( winError != ERROR_ALREADY_EXISTS && process == STI_EXCHANGE_READONLY_ID )
	{
		CloseHandle(shmHandle);
		return STI_EXCHANGE_ERROR_NOSHARE;
	}

	if ( process == STI_EXCHANGE_READONLY_ID )
		exchange = (StiExchangeData *) MapViewOfFile(shmHandle, FILE_MAP_READ, 0, 0, 0);
	else
		exchange = (StiExchangeData *) MapViewOfFile(shmHandle, FILE_MAP_WRITE, 0, 0, 0);

	if ( exchange == NULL )
	{
		exchange = (StiExchangeData *)0;
		return STI_EXCHANGE_ERROR_SMEMORY;
	}

	if (exchange->processState & (process << STI_EXCHANGE_CONNECT_SHIFT))
	{
		unsigned short errorCode = (unsigned short)(exchange->processState & STI_EXCHANGE_CONNECTED_FIELD) >> STI_EXCHANGE_CONNECT_SHIFT;
		Disconnect ();
		return errorCode;
	}

	if ( ( process == STI_EXCHANGE_LAUNCHER_ID 
		|| process == STI_EXCHANGE_MANAGER_ID )
		 && (exchange->processState & STI_EXCHANGE_CONNECTED_FIELD) != 0 )
	{
		unsigned short errorCode = (unsigned short)(exchange->processState & STI_EXCHANGE_CONNECTED_FIELD) >> STI_EXCHANGE_CONNECT_SHIFT;
		Disconnect ();
		return errorCode;
	}

	if ( process == STI_EXCHANGE_TESTSCAPE_ID 
		 && ( exchange->processState & STI_EXCHANGE_MANAGER_ID 
		 || exchange->processState & STI_EXCHANGE_DEBUGGER_ID ) ) 
	{
		unsigned short errorCode = (unsigned short)(exchange->processState & STI_EXCHANGE_CONNECTED_FIELD) >> STI_EXCHANGE_CONNECT_SHIFT;
		Disconnect ();
		return errorCode;
	}

	if ( ( process == STI_EXCHANGE_DEBUGGER_ID 
		|| process == STI_EXCHANGE_WIZARD_ID )
		 && !(exchange->processState & STI_EXCHANGE_TESTSCAPE_ID) )
	{
		unsigned short errorCode = (unsigned short)(exchange->processState & STI_EXCHANGE_CONNECTED_FIELD) >> STI_EXCHANGE_CONNECT_SHIFT;
		Disconnect ();
		return errorCode;
	}

	ownProcess = process;

	if ( process != STI_EXCHANGE_READONLY_ID )
		exchange->processState |= process << STI_EXCHANGE_CONNECT_SHIFT;

	return STI_EXCHANGE_CONNECT_SUCCESS;
}

unsigned short StiExchange::GetConnected ( void )
{
	HANDLE Handle  = CreateFileMapping(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, 1, STI_EXCHANGE_MEMORY_ID);
	DWORD winError = GetLastError();
    if (Handle == NULL)
		return 0;

	if (winError != ERROR_ALREADY_EXISTS)
	{
		CloseHandle(Handle);
		return 0;
	}

	StiExchangeData * peek = (StiExchangeData *) MapViewOfFile(Handle, FILE_MAP_READ, 0, 0, 0);

	if ( peek == NULL )
		return 0;

	unsigned short processes = (unsigned short)(peek->processState & STI_EXCHANGE_CONNECTED_FIELD) >> STI_EXCHANGE_CONNECT_SHIFT;

	UnmapViewOfFile((void *) peek);
	CloseHandle(Handle);

	return processes;
}


StiExchange::StiExchange ()
{
	exchange = (StiExchangeData *) 0;
	ownProcess = 0;
}
	
StiExchange::~StiExchange ()
{
	if (exchange)
	{
		Disconnect();
	}
}

bool StiExchange::Disconnect	( void )
{
	if ( exchange )
	{
		if ( ownProcess != STI_EXCHANGE_READONLY_ID )
		{
			exchange->processState &= ~(ownProcess << STI_EXCHANGE_CONNECT_SHIFT);
			exchange->processState &= ~(ownProcess << STI_EXCHANGE_ACKNOWLEDGE_SHIFT);
		}

		UnmapViewOfFile((void *) exchange);
		CloseHandle(shmHandle);
		shmHandle = INVALID_HANDLE_VALUE;
		exchange = (StiExchangeData *) 0;
		ownProcess = 0;
		return true;
	}

	return false;
}

//void StiExchange::DataReady ( bool readyFlag )
//{
//	if (!exchange)
//		throw StiException (SharedNotFound);
//
//	if (readyFlag)
//		exchange->stateFlag |= STI_EXCHANGE_DATA_READY;
//	else
//		exchange->stateFlag &= ~STI_EXCHANGE_DATA_READY;
//}
//
//bool StiExchange::DataReady ( void )
//{
//	if (!exchange)
//		throw StiException (SharedNotFound);
//
//	if (exchange->stateFlag & STI_EXCHANGE_DATA_READY)
//		return true;
//	else
//		return false;
//}

void StiExchange::Acknowledge ( bool acknowledgeFlag)
{
	if (!exchange || ( ownProcess == STI_EXCHANGE_READONLY_ID ) )
		throw StiException (SharedNotFound);

	unsigned long processAcknowledge = ownProcess << STI_EXCHANGE_ACKNOWLEDGE_SHIFT;

	if (acknowledgeFlag)
		exchange->processState |= processAcknowledge;
	else
		exchange->processState &= ~processAcknowledge;
}

bool StiExchange::Acknowledge ( unsigned short process )
{
	if (!IsProcessValid (process) )
		return false;

	if (!exchange)
		throw StiException (SharedNotFound);

	unsigned long processAcknowledge = process << STI_EXCHANGE_ACKNOWLEDGE_SHIFT;

	if (processAcknowledge & exchange->processState )
		return true;
	else
		return false;
}

bool StiExchange::Connected ( unsigned short process )
{
	if (!IsProcessValid (process) )
		return false;

	if (!exchange)
		throw StiException (SharedNotFound);

	unsigned long processConnected = process << STI_EXCHANGE_CONNECT_SHIFT;

	if (processConnected & exchange->processState )
		return true;
	else
		return false;
}

unsigned short StiExchange::Connected ( void )
{
	if (!exchange)
		throw StiException (SharedNotFound);

	return (unsigned short) ( ( exchange->processState & STI_EXCHANGE_CONNECTED_FIELD ) >> STI_EXCHANGE_CONNECT_SHIFT );
}

void StiExchange::TestScapeVersion ( CString version)
{
	if (!exchange || ( ownProcess == STI_EXCHANGE_READONLY_ID ) )
		throw StiException (SharedNotFound);

	if (version.GetLength () <= 255)
		strcpy (exchange->TestScapeVersion, (LPCTSTR) version);
	else
	{
		memcpy (exchange->TestScapeVersion, (LPCTSTR) version, 255);
		exchange->TestScapeVersion[255] = '\0';
	}
}

CString StiExchange::TestScapeVersion ( void )
{
	if (!exchange)
		throw StiException (SharedNotFound);

	return CString (exchange->TestScapeVersion);
}

unsigned char StiExchange::accountType ( void )
{
	if (!exchange)
		throw StiException (SharedNotFound);

	return exchange->accountType;
}

void StiExchange::accountType ( unsigned char AType)
{
	if (!exchange || ( ownProcess == STI_EXCHANGE_READONLY_ID ) )
		throw StiException (SharedNotFound);

	exchange->accountType = AType;
}

void StiExchange::userName ( CString name)
{
	if (!exchange || ( ownProcess == STI_EXCHANGE_READONLY_ID ) )
		throw StiException (SharedNotFound);

	if (name.GetLength () <= 255)
		strcpy (exchange->userName, (LPCTSTR) name);
	else
	{
		memcpy (exchange->userName, (LPCTSTR) name, 255);
		exchange->userName[255] = '\0';
	}
}

CString StiExchange::userName ( void )
{
	if (!exchange)
		throw StiException (SharedNotFound);

	return CString (exchange->userName);
}

void StiExchange::WizardInfo ( CString info )
{
	if (!exchange || ( ownProcess == STI_EXCHANGE_READONLY_ID ) )
		throw StiException (SharedNotFound);

	if (info.GetLength () <= 255)
		strcpy (exchange->WizardInfo, (LPCTSTR) info);
	else
	{
		memcpy (exchange->WizardInfo, (LPCTSTR) info, 255);
		exchange->WizardInfo[255] = '\0';
	}
}

CString StiExchange::WizardInfo ( void )
{
	if (!exchange)
		throw StiException (SharedNotFound);

	return CString (exchange->WizardInfo);
}

void StiExchange::TestProgramFile ( CString file )
{
	if (!exchange || ( ownProcess == STI_EXCHANGE_READONLY_ID ) )
		throw StiException (SharedNotFound);

	if (file.GetLength () <= 1023)
		strcpy (exchange->TestProgramFile, (LPCTSTR) file);
	else
	{
		memcpy (exchange->TestProgramFile, (LPCTSTR) file, 1023);
		exchange->userName[1023] = '\0';
	}
}

CString StiExchange::TestProgramFile ( void )
{
	if (!exchange)
		throw StiException (SharedNotFound);

	return CString (exchange->TestProgramFile);
}


bool StiExchange::AcknowledgeWait ( unsigned char flags, unsigned short process,
								    unsigned long timeout, unsigned long interval,
									HANDLE processId)
{
	clock_t startT = clock();		// Get the time when we start.
	clock_t finishT;

	if (!IsProcessValid (process) )
		return false;

	if ( process == ownProcess )
		return false;

	if (!exchange || ( ownProcess == STI_EXCHANGE_READONLY_ID ) )
		throw StiException (SharedNotFound);
	
	if ( flags & STI_EXCHANGE_ACKNOWLEDGE_CLEAR )
	{
		exchange->processState &= ~(process << STI_EXCHANGE_ACKNOWLEDGE_SHIFT);
	}

	if ( !(flags & STI_EXCHANGE_ACKNOWLEDGE_FORCE) )
	{
		if ( !Connected ( process ) )
			return false;
	}

	if ( Acknowledge ( process ) )
	{
		exchange->processState &= ~(process << STI_EXCHANGE_ACKNOWLEDGE_SHIFT);
		return true;
	}

	if ( interval && timeout && (interval > timeout) )
		interval = timeout;

	while ( true )
	{
		if ( processId != NULL )
			WaitForInputIdle (processId, interval);
		else
			Sleep ( interval );

		finishT = clock();

		if ( Acknowledge ( process ) )
		{
			exchange->processState &= ~(process << STI_EXCHANGE_ACKNOWLEDGE_SHIFT);
			return true;
		}

		if ( timeout && ( (double)(finishT - startT) / CLOCKS_PER_SEC * 100 ) > timeout )
			return false;
	}
}

bool StiExchange::ProcessWait  ( unsigned short process, unsigned long timeout, unsigned long interval )
{
	clock_t startT = clock();		// Get the time when we start.
	clock_t finishT;

	if (!IsProcessValid (process) )
		return false;

	if ( process == ownProcess )
		return true;

	if (!exchange)
		throw StiException (SharedNotFound);
	
	if ( Connected ( process ) )
		return true;

	if ( interval && timeout && (interval > timeout) )
		interval = timeout;

	while ( true )
	{
		Sleep ( interval );

		finishT = clock();

		if ( timeout && ( (double)(finishT - startT) / CLOCKS_PER_SEC * 100 ) > timeout )
			return false;

		if ( Connected ( process ) )
			return true;
	}
}




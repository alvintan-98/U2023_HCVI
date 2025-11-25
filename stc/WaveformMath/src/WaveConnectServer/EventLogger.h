//================================================================================================================================
//	EventLogger.h
//	This file contains the class definition for the EventLogger class.
//
//	The purpose of this class is simply to register the calling application in the Windows Registry
//	to enable messages to be logged to the Application Log (as seen in EventViewer).
//
//	It consists of the following functions:
//	
//	install()		-	performs the Windows Registry entry required to log entries. (Requires correct path and service name.)
//	logEvent(...)	-	logs an event into the application log. (Requires message to log and service name.)
//
//	You also must #include your message constants include file, generated from the .mc,
//	somewhere in your project. You must also include the .rc file in your build. See documentation
//	on MC.EXE.
//================================================================================================================================

#ifndef EVENTLOGGER_H
#define EVENTLOGGER_H

//-------------------------------------------------------------------
#include <windows.h>
//-------------------------------------------------------------------

#define	registryBaseEventLogKey		"SYSTEM\\CurrentControlSet\\Services\\EventLog\\Application\\"
#define	filePathValueName			"EventMessageFile"
#define	typesSupportedValueName		"TypesSupported"
#define	errorLevelValueName			"ErrorLevel"

#define	defaultBufferSize			256


class EventLogger {
private:
	char* eventSourceName;		//	Event source name
	char* pathToFile;			//	Path to file with messages

	HANDLE eventSource;			//	Handle of this event source

	//	Level of which events get logged to the EventLog:
	//	0 = none
	//	1 = errors
	//	2 = warnings
	//	3 = informational
	//	4 = everything
	long errorLevel;

public:
	EventLogger( const char* sourceName ) {
		//	Get the length to allocate for our log event source's name
		int ServiceNameLength = strlen( sourceName );
		eventSourceName = new char[ ServiceNameLength + 1 ];
		pathToFile = new char[ defaultBufferSize ];

		//	Set the event source name
		strcpy( eventSourceName, sourceName );

		eventSource = NULL;

		//	Log nothing by default
		errorLevel = 0;
		
		//	Make sure we have installed our event source in the system registry
		//install( "C:\\Program Files\\Microsoft Visual Studio\\MyProjects\\WaveConnectServer\\Debug\\WaveConnectServer.dll" );
		install( NULL );
	};

	~EventLogger(){
		//	Unregister our event source
		if( eventSource != NULL ) {
			::DeregisterEventSource( eventSource );
		}
		delete[] eventSourceName;
		delete[] pathToFile;
	};

	//================================================================================================================================
	// Function name	: Install
	// Description	    : Adds the required registry entries for the object - preferrably if they don't exist already.
	// Return type		: void
	void install( const char* path ) {
		//-------------------------------------------------------------------
		//	HKEY_LOCAL_MACHINE\SYSTEM\CurrentControlSet\Services\EventLog\Application\<AppName>
		//	This is the required KEY, there are 2 required VALUES
		//-------------------------------------------------------------------

		// make registry entries to support logging messages
		// Add the source name as a subkey under the Application
		// key in the EventLog service portion of the registry.
		char szKey[ defaultBufferSize ];
		HKEY hKey = NULL;
		strcpy( szKey, registryBaseEventLogKey );
		strcat( szKey, eventSourceName );
		
		//	Create and/or open the HKEY for writing to.
		::RegCreateKey( HKEY_LOCAL_MACHINE, szKey, &hKey );

		//	Add the Event ID message-file name to the 'EventMessageFile' subkey.
		//	If none is specified, try to get it from the calling program
		// Get the executable file path
		if( path == NULL ) {
			::GetModuleFileName( GetModuleHandle( eventSourceName ), pathToFile, defaultBufferSize );
		}
		else {
			strcpy( pathToFile, path );
		}

		::RegSetValueEx( hKey, filePathValueName, 0, REG_EXPAND_SZ, (CONST BYTE*)pathToFile, strlen( pathToFile ) + 1 );

		//	Set the "TypesSupported" flag - this cryptic statement comes out to 0x00000007 and doesn't seem 
		//	to do very much.
		DWORD dwData = EVENTLOG_ERROR_TYPE | EVENTLOG_WARNING_TYPE | EVENTLOG_INFORMATION_TYPE;
		::RegSetValueEx( hKey, typesSupportedValueName, 0, REG_DWORD, (CONST BYTE*)&dwData, sizeof(DWORD) );
		
		//	Close the HKEY, done writing.
		::RegCloseKey( hKey );
	};

	//================================================================================================================================
	// Function name	: LogEvent
	// Description	    : This function makes an entry into the application event log.
	// Return type		: void 
	// Argument         : DWORD messageID
	// Argument         : const _TCHAR* pszS1
	// Argument         : const _TCHAR* pszS2
	// Argument         : const _TCHAR* pszS3
	void logEvent( DWORD messageID, const char* pszS1, const char* pszS2, const char* pszS3 ) {
		const char* ps[3];
		ps[0] = pszS1;
		ps[1] = pszS2;
		ps[2] = pszS3;

		int numValidStrings = 0;
		for( int i = 0; i < 3; i++ ) {
			if( ps[i] != NULL ) {
				numValidStrings++;
			}
		}

		//	We get the severity of the message from its ID representation.
		USHORT eventType = EVENTLOG_SUCCESS;
		int messageErrorLevel = 4;

		if( (messageID & 0x40000000) == 0x40000000 ) {
			eventType = EVENTLOG_INFORMATION_TYPE;
			messageErrorLevel = 3;
		}
		if( (messageID & 0x80000000) == 0x80000000 ) {
			eventType = EVENTLOG_WARNING_TYPE;
			messageErrorLevel = 2;
		}
		if( (messageID & 0xC0000000) == 0xC0000000 ) {
			eventType = EVENTLOG_ERROR_TYPE;
			messageErrorLevel = 1;
		}

		//	We compare that to the current log level that we are at and log the event if it is
		//	MORE severe than our errorLevel - the lower the number the more severe the errors
		//	which are printed out.
		if( errorLevel >= messageErrorLevel ) {

			// Register the event source if it is not already registered
			if ( eventSource == NULL )
				eventSource = ::RegisterEventSource( NULL, eventSourceName ); // ( Local Machine, Source Name )

			if ( eventSource )
				::ReportEvent( eventSource, eventType, 0, messageID, NULL, numValidStrings, 0, ps, NULL );
		}
	};


	//===============================================================================================================================
	// Function name	: writeErrorLevel
	// Description	    : 
	//	
	//	This writes the errorlevel specified to the registry key specified. If no key is specified, it defaults to the 
	//	same hKey the application uses to register itself with the Windows EventLog (a relatively logical place to store
	//	the information anyway). It uses the Value name "ErrorLevel".
	//
	//	A value of < 0 will instruct it to write an error level of 0 only if there is no value in the current registry key.
	//	
	// Return type		: void 
	// Argument         :  int newErrorLevel
	// Argument         : const _TCHAR registryKey
	void writeErrorLevel( long newErrorLevel, const HKEY* hKeyBase, const char* regKey, const char* registryValueName ) {
		HKEY _hKeyBase = HKEY_LOCAL_MACHINE;
		char* _regKey = new _TCHAR[ defaultBufferSize ];
		char* _regValName = new char[ defaultBufferSize / 4 ];

		//	If we have an HKEY base, set it (i.e. HKEY_LOCAL_MACHINE)
		if( hKeyBase != NULL ) {
			_hKeyBase = *hKeyBase;
		}

		//	If we have a RegistryKey (i.e. SYSTEM\something\somethingelse)
		if( regKey != NULL && strlen( regKey ) < defaultBufferSize ) {
			strcpy( _regKey, regKey );
		}
		else {
			strcpy( _regKey, registryBaseEventLogKey );
			strcat( _regKey, eventSourceName );
		}

		HKEY hKey;
		//	Get the hKey to write to
		::RegCreateKey( _hKeyBase, _regKey, &hKey );

		//	If we have a registry value name, set it
		if( registryValueName != NULL && strlen( registryValueName ) < (defaultBufferSize / 4) ) {
			strcpy( _regValName, registryValueName );
		} else {
			strcpy( _regValName, errorLevelValueName );
		}

		//	If we have a value in the registry already, and error level is < 0, don't write anything
		//	or else write a 0 if we are passed a value < 0, any positive value we write regardless.
		if( newErrorLevel < 0 ) {
			if( ERROR_SUCCESS != ::RegQueryValueEx( hKey, _regValName, 0, NULL, NULL, NULL )) {
				newErrorLevel = 0;
				::RegSetValueEx( hKey, _regValName, 0, REG_DWORD, (CONST BYTE *)&newErrorLevel, sizeof( newErrorLevel ) );
			}
		} else {
			::RegSetValueEx( hKey, _regValName, 0, REG_DWORD, (CONST BYTE *)&newErrorLevel, sizeof( newErrorLevel ) );
		}

		::RegCloseKey( hKey );

		delete[] _regKey;
		delete[] _regValName;
	};


	//================================================================================================================================
	// Function name	: readErrorLevel
	// Description	    : 
	// Return type		: int 
	// Argument         :  const HKEY* hKeyBase
	// Argument         : const _TCHAR* regKey
	// Argument         : const _TCHAR* registryValueName
	int readErrorLevel( const HKEY* hKeyBase, const char* regKey, const char* registryValueName ) {
		long newErrorLevel = 0;
		DWORD type;
		DWORD length = sizeof( newErrorLevel );

		HKEY _hKeyBase = HKEY_LOCAL_MACHINE;
		char* _regKey = new char[ defaultBufferSize ];
		char* _regValName = new char[ defaultBufferSize / 4 ];

		//	If we have an HKEY base, set it (i.e. HKEY_LOCAL_MACHINE)
		if( hKeyBase != NULL ) {
			_hKeyBase = *hKeyBase;
		}

		//	If we have a RegistryKey (i.e. SYSTEM\something\somethingelse)
		if( regKey != NULL && _tcsclen( regKey ) < defaultBufferSize ) {
			strcpy( _regKey, regKey );
		}
		else {
			strcpy( _regKey, registryBaseEventLogKey );
			strcat( _regKey, eventSourceName );
		}

		HKEY hKey;

		//	Get the hKey to read from
		::RegOpenKeyEx( _hKeyBase, _regKey, 0, KEY_READ, &hKey);

		//	If we have a registry value name, set it
		if( registryValueName != NULL && _tcsclen( registryValueName ) < (defaultBufferSize / 4) ) {
			strcpy( _regValName, registryValueName );
		} else {
			strcpy( _regValName, errorLevelValueName );
		}

		//	Check the registry value to see what error level we are at.
		::RegQueryValueEx( hKey, _regValName, 0, &type, (BYTE *)&newErrorLevel, &length );
		::RegCloseKey( hKey );

		errorLevel = newErrorLevel;

		delete[] _regKey;
		delete[] _regValName;

		return newErrorLevel;
	};
};

//------------------------------------------------------

#endif	//	EVENTLOGGER_H
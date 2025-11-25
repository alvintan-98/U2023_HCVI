#ifndef TESTSCAPEEXCHANGE_H
#define TESTSCAPEEXCHANGE_H

// NOTE:
// To retain backward compatibility DO NOT remove any entries from this structure 
// and add new entries only at the end of the structure.

typedef struct 
{
	unsigned long dataSize;			// Sould always contain size of this structure
	unsigned long processState;
	unsigned char accountType;
			 char userName[256];
	         char TestScapeVersion[256];
			 char WizardInfo[256];
			 char TestProgramFile[1024];
} StiExchangeData;

#define STI_EXCHANGE_CURRENT_VERSION		0x0001

#define STI_EXCHANGE_CONNECTED_FIELD		0x0000FFFF
#define STI_EXCHANGE_ACKNOWLEDGE_FIELD		0xFFFF0000

#define STI_EXCHANGE_LAUNCHER_ID			0x0001
#define STI_EXCHANGE_TESTSCAPE_ID			0x0002
#define STI_EXCHANGE_MANAGER_ID				0x0004
#define STI_EXCHANGE_DEBUGGER_ID			0x0008
#define STI_EXCHANGE_WIZARD_ID				0x0010

#define STI_EXCHANGE_MAX_ID                 0x0010	// Must match last thing in the list above
#define STI_EXCHANGE_READONLY_ID            0x8000


#define STI_EXCHANGE_CONNECT_SUCCESS		0x0000
#define STI_EXCHANGE_CONNECT_FAIL			0x8000
#define STI_EXCHANGE_ERROR_INVALIDID		0x1000	// Supplied id is invalid
#define STI_EXCHANGE_ERROR_CONNECTED		0x2000	// Already connected
#define STI_EXCHANGE_ERROR_SMEMORY			0x3000	// Shared memory failure
#define STI_EXCHANGE_ERROR_NOSHARE          0x4000  // Shared memory doesn't exist (for read-only processes) 

#define STI_EXCHANGE_CONNECT_SHIFT			 0
#define STI_EXCHANGE_ACKNOWLEDGE_SHIFT		16

typedef enum StiExchangeWaitStatus
{
	STI_EXCHANGE_ACKNOWLEDGE_SUCCESS = 0,		// Acknowledge flag was successfully received
	STI_EXCHANGE_ACKNOWLEDGE_TIMEOUT,			// Acknowledge flag was not received before timeout
	STI_EXCHANGE_ACKNOWLEDGE_PRESENT,			// Acknowledge flag was present at the first check
	STI_EXCHANGE_ACKNOWLEDGE_NOPROCESS,			// Answering process is not connected.
	STI_EXCHANGE_ACKNOWLEDGE_TIMEOUT_NOPROCESS	// Answering process is not connected at the timeout.
};

#define STI_EXCHANGE_ACKNOWLEDGE_CLEAR		0x01		// Clear acknowledge flag at start.
#define STI_EXCHANGE_ACKNOWLEDGE_FORCE		0x02		// Wait even if answering process is not present.

#define STI_EXCHANGE_MEMORY_ID "TestScapeExchange"

class StiExchange
{
public:
	StiExchange ();
	~StiExchange ();

	// Attempts to connect to the shared memory.
	// Launcher will fail to connect if either Launcher or TestScape is already connected.
	// Other processes will fail to connect if process with the same id is already connected.
	// Also will fail, if successful connection is already established.
	// This function returns 0 on success, otherwise it returns or mask for connected processes
	// or 0xFF for general failure.
	unsigned short Connect ( unsigned short process );

	// Disconnects from shared memory
	bool Disconnect	( void );

	// Returns IDs of connected processes
	static unsigned short GetConnected ( void );

	// Sets/Clears DataReady flag
	// Note, this call will raise an exception, if not connected to the shared memory.
//	void DataReady ( bool );

	// Reads DataReady flag
	// Note, this call will raise an exception, if not connected to the shared memory.
//	bool DataReady ( void );

	// Sets/Clears Acknowledge flag
	void Acknowledge ( bool );

	// Reads Acknowledge flag for specified process.
	bool Acknowledge ( unsigned short process );

	// Reads Connection status for specified process.
	bool Connected ( unsigned short process );
	unsigned short Connected ( void );

	// Sets TestScape Version (max length 255 symbols)
	void TestScapeVersion ( CString );

	// Reads TestScape Version.
	CString TestScapeVersion ( void );

	unsigned char accountType ( void );
	void accountType ( unsigned char );

	void userName ( CString );
	CString userName ( void );

	void WizardInfo ( CString );
	CString WizardInfo ( void );

	void TestProgramFile ( CString );
	CString TestProgramFile ( void );

	// Wait Functions:
	// -------------------------------

	// This function waits for the Acknowledge Flag of the process specified by id.
	// If acknowledge flags received, it is cleared before this call returns.
	// Returns false if processId matches caller's id or invalid.
	// Timeout and interval are specified in milliseconds.
	// Set timeout to zero for infinite wait.
	// Setting interval to zero, will force this call to check for Acknowledge flag only when
	//    no other process is active. This may never happen.
	// Interval set above timeout will be forced to timeout value, except for timeout = 0.
	// Returns false if timeout occured, otherwise true. Timeout always occurs if interval is
	//    greater or equal to timeout or zero. Timeout never occurs if timeout set to zero.
	// Setting either timeout or interval to zero can lead to process lock up.
	// Note, this call will raise an exception, if not connected to the shared memory.
	bool AcknowledgeWait ( unsigned char flags, unsigned short process,
						   unsigned long timeout = 600, unsigned long interval = 5,
						   HANDLE processId = NULL);

	// This function waits for the "opponent's" process specified by its id to connect to shared memory.
	// Returns true if processId matches caller's id.
	// Timeout and interval are specified in milliseconds.
	// Set timeout to zero for infinite wait.
	// Setting interval to zero, will force this call to check for Acknowledge flag only when
	//    no other process is active. This may never happen.
	// Interval set above timeout will be forced to timeout value.
	// Returns false if timeout occured, otherwise true. Timeout always occurs if interval is
	//    greater or equal to timeout or zero. Timeout never occurs if timeout set to zero.
	// Setting either timeout or interval to zero can lead to process lock up.
	bool ProcessWait  ( unsigned short process, unsigned long timeout = 600, unsigned long interval = 5 );

private:
	static bool IsProcessValid ( unsigned short process );

	StiExchangeData * exchange;
	HANDLE shmHandle;

	unsigned short ownProcess;
};







#endif  TESTSCAPEEXCHANGE_H
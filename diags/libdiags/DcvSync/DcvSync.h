////////////////////////////////////////////////////////////////////////////////
// File:        DcvSync.h
//
// Class definition for generic Sync base class.  The comments pertaining to
// each member function are in the implementation file (DcvSync.cpp).  
//
////////////////////////////////////////////////////////////////////////////////

#ifndef INC_DCVSYNC
#define INC_DCVSYNC

#ifndef WIN32
#define DCVSYNC_API	/*nothing*/
#define DCVSYNC_DATA	extern
#define DCVSYNC_CLASS	/*nothing*/
#else  /* WIN32 */
#ifdef DCVSYNC_DLL
#define DCVSYNC_API	__declspec(dllexport)
#define DCVSYNC_DATA	extern __declspec(dllexport)
#define DCVSYNC_CLASS	__declspec(dllexport)
#else
#define DCVSYNC_API	__declspec(dllimport)
#define DCVSYNC_DATA	extern __declspec(dllimport)
#define DCVSYNC_CLASS	__declspec(dllimport)
#endif
#endif /* WIN32 */

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

class DCVSYNC_CLASS DcvSync
{
public:
  DcvSync();
  ~DcvSync();

	virtual bool 	syncBusInit(int slot);
	virtual bool 	syncBusMasterEnable(int slot, int sync_line);
	virtual bool 	syncBusMasterDisable(int slot, int sync_line);
  virtual bool 	syncBusSlaveEnable(int slot, int sync_line);
  virtual bool 	syncBusTriggerReset(int slot, int sync_line);
  virtual bool 	syncBusCPUTrigger(int slot, int sync_line);
  virtual bool 	syncBusTriggerRead(int slot, int sync_line);
};

// Global data

// Global System sync used for Checker
DCVSYNC_DATA DcvSync			*g_sync;		// ptr to sync object

#endif /* INC_DCVSYNC */

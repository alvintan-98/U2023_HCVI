////////////////////////////////////////////////////////////////////////////////
// File:        sba_DcvSync.h
//
// Detailed comments on DcvSync functions appear in the base class
// (DcvSync.cpp).  The comments in this file are mainly limited to pointing out
// implementation details, and differences from the generic behavior.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef INC_SBA_DCVSYNC
#define INC_SBA_DCVSYNC

#ifndef   WIN32
#define SBA_DCVSYNC_API	/*nothing*/
#define SBA_DCVSYNC_DATA	extern
#define SBA_DCVSYNC_CLASS	/*nothing*/
#else  /* WIN32 */
#ifdef SBA_DCVSYNC_DLL
#define SBA_DCVSYNC_API	__declspec(dllexport)
#define SBA_DCVSYNC_DATA	extern __declspec(dllexport)
#define SBA_DCVSYNC_CLASS	__declspec(dllexport)
#else
#define SBA_DCVSYNC_API	__declspec(dllimport)
#define SBA_DCVSYNC_DATA	extern __declspec(dllimport)
#define SBA_DCVSYNC_CLASS	__declspec(dllimport)
#endif
#endif /* WIN32 */

#include "DcvSync.h"

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
class SBA_DCVSYNC_CLASS sba_dcvsync	:	public DcvSync
{
public:
				sba_dcvsync();
				~sba_dcvsync();

	virtual bool 	syncBusInit(int slot);
	virtual bool 	syncBusMasterEnable(int slot, int line);
	virtual bool 	syncBusMasterDisable(int slot, int line);
  virtual bool 	syncBusSlaveEnable(int slot, int line);
  virtual bool 	syncBusTriggerReset(int slot, int line);
  virtual bool 	syncBusCPUTrigger(int slot, int line);	
  virtual bool 	syncBusTriggerRead(int slot, int line);

private:
  unsigned int    first_syncLine;
  unsigned int    last_syncLine;
  bool dcvSync_object_init();
 	bool			valid_SyncLine(unsigned short sync_line, const char *calling_func);
	void			*sba_ptr;

};

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

#endif /* INC_SBA_DCVSYNC */

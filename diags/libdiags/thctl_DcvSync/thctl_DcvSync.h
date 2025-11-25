////////////////////////////////////////////////////////////////////////////////
// File:        thctl_DcvSync.h
//
// Detailed comments on DcvSync functions appear in the base class
// (DcvSync.cpp).  The comments in this file are mainly limited to pointing out
// implementation details, and differences from the generic behavior.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef INC_THCTL_DCVSYNC
#define INC_THCTL_DCVSYNC

#ifndef   WIN32
#define THCTL_DCVSYNC_API	/*nothing*/
#define THCTL_DCVSYNC_DATA	extern
#define THCTL_DCVSYNC_CLASS	/*nothing*/
#else  /* WIN32 */
#ifdef THCTL_DCVSYNC_DLL
#define THCTL_DCVSYNC_API	__declspec(dllexport)
#define THCTL_DCVSYNC_DATA	extern __declspec(dllexport)
#define THCTL_DCVSYNC_CLASS	__declspec(dllexport)
#else
#define THCTL_DCVSYNC_API	__declspec(dllimport)
#define THCTL_DCVSYNC_DATA	extern __declspec(dllimport)
#define THCTL_DCVSYNC_CLASS	__declspec(dllimport)
#endif
#endif /* WIN32 */

#include "DcvSync.h"
#include "testerbus/eventbus/EventFolder.h"
#include <memory>

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
class THCTL_DCVSYNC_CLASS thctl_dcvsync	:	public DcvSync
{
public:
				thctl_dcvsync();
				~thctl_dcvsync();

	virtual bool 	syncBusInit(int slot);
	virtual bool 	syncBusMasterEnable(int slot, int line);
	virtual bool 	syncBusMasterDisable(int slot, int line);
  virtual bool 	syncBusSlaveEnable(int slot, int line);
  virtual bool 	syncBusTriggerReset(int tbusSlot, int evNum);
  virtual bool 	syncBusCPUTrigger(int tbusSlot, int evNum);	
  virtual bool 	syncBusTriggerRead(int tbusSlot, int evNum);

private:

  std::shared_ptr<LTXC::Core::EventFolder> tmpFolder;
  std::shared_ptr<LTXC::Core::EventFolder> tmpFolderRcv;
  LTXC::Core::EventMessage *evMsg;
  LTXC::Core::EventMessage *evMsgRcv;
  unsigned int    first_syncLine;
  unsigned int    last_syncLine;
  bool dcvSync_object_init();
 	bool			valid_SyncLine(unsigned short sync_line, const char *calling_func);
};

// ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

#endif /* INC_THCTL_DCVSYNC */

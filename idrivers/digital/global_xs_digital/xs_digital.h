#ifndef XS_DIGITAL_DRIVER_H
#define XS_DIGITAL_DRIVER_H

#include "UnisonDriver.h"
///////////////////////////////////////////////////////
// xs_digital.h
// This is a global driver for all digital flavors in
// the X series. It has to respond to all corresponding
// hardware types.
///////////////////////////////////////////////////////

#define XS_NAME    	 "global_xs_digital"
#define XS_GENERIC_NAME  "digital"
#define XS_VERSION       BUILD_ID

class XS_DIGITAL_DRIVER : public UTL_DRIVER
{
	static int HWTypeFX1;
	static int HWTypeFXHV;
	static int HWTypeFX2;
	static int HWTypeFXHS;
	static int HWTypeTMBDFX;
public:

	XS_DIGITAL_DRIVER();
	~XS_DIGITAL_DRIVER();
	void Initialize( UTL_DRIVER_MODE driver_mode);
	void SetBoardIDs( std::vector< UTL_BOARD_ENTRY >&crate_board_info, bool &OkayToUnload );
	UTL_DRIVER::UTL_BOARD_ENTRY_LIST &GetBoardIDs(bool &OkayToUnload) const;    
	void ProcessEvent (UTL_DRIVER_EVENT driver_event);
	void PreInitialize();
    	void InitializeBurst();
    	void InitializeCapture();
	void InitializeDspSend();
	void InitializeDspCapt();
	void InitializeFailLog();
	void InitializeFlags();
	void InitializeMisc();
	void InitializeMto();
	void InitializeSync();
	void InitializeFixtureCal();
	static int GetFX1HWType  () { return HWTypeFX1; }
	static int GetFX2HWType  () { return HWTypeFX2; }
	static int GetFXHSHWType () { return HWTypeFXHS; }
	static int GetFXHVHWType () { return HWTypeFXHV; }
	static utl_HWAttr &GetHwAttrFilter();
};

#endif // #ifndef XS_DIGITAL_DRIVER_H



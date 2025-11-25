// Use the correct upto date header files from the Kalos Source Tree.
#include "stdafx.h"
// #include <deviceif.h>
#include <errcodes.h>
#include "kalos_compat.h"


typedef struct kph_dut_tag
{
//  ULONG dut_bits[(MAX_KPH_SUPPORTED_DUT_STRUCT*4)];
  ULONG dut_bits[64];
//  unsigned long *dut_bits;
} KPH_DUT_MASK;



#if 0
typedef const char * (CALLBACK* KNET_PCSTR_VOID_FUNC) (void);

typedef void         (CALLBACK* KNET_VOID_PCSTR_FUNC) (const char * pStr);
typedef void         (CALLBACK* KNET_VOID_VOID_FUNC)  (void);

typedef int          (CALLBACK* KNET_INT_PCSTR_FUNC)  (const char * pStr);
typedef int          (CALLBACK* KNET_INT_PSTR_FUNC)   (char * pStr);


typedef KPH_DUT_MASK     (* KNET_DMASK_VOID_FUNC) (void);
#else
typedef const char * (* KNET_PCSTR_VOID_FUNC) (void);

typedef void         (* KNET_VOID_PCSTR_FUNC) (const char * pStr);
typedef void         (* KNET_VOID_VOID_FUNC)  (void);

typedef int          (* KNET_INT_PCSTR_FUNC)  (const char * pStr);
typedef int          (* KNET_INT_PSTR_FUNC)   (char * pStr);


typedef KPH_DUT_MASK     (* KNET_DMASK_VOID_FUNC) (void);
typedef unsigned long * (* KNET_ULONG_VOID_FUNC) (void);
#endif


KNET_PCSTR_VOID_FUNC knet_GetKnetVersion    = NULL;
//KNET_PCSTR_VOID_FUNC knet_GetKpjFile        = NULL;
KNET_PCSTR_VOID_FUNC knet_GetKpjConfig      = NULL;
KNET_PCSTR_VOID_FUNC knet_GetKpjSelection   = NULL;
//KNET_PCSTR_VOID_FUNC knet_GetSitemapFile    = NULL;

KNET_VOID_PCSTR_FUNC knet_SetDevice         = NULL;
KNET_PCSTR_VOID_FUNC knet_GetDevice         = NULL;

KNET_VOID_VOID_FUNC  knet_update_wafer_info = NULL;

KNET_INT_PCSTR_FUNC  knet_SetCurrentFlow    = NULL;
KNET_INT_PSTR_FUNC   knet_GetCurrentFlow    = NULL;

KNET_DMASK_VOID_FUNC knet_GetFPDutMask      = NULL;
// KNET_ULONG_VOID_FUNC knet_GetFPDutMask      = NULL;
KNET_VOID_VOID_FUNC  knet_SendWaferMaskReady = NULL;

int k_compat_learn_library(knet_version *loadVersion)
{
    HMODULE hm = NULL;

	knet_version kV;
	strcpy(kV.verStr, "PRE 1.8"); // Default unknown condition.
	kV.Tester_Version = 1;
	kV.OS_major_Version = 7;
	kV.OS_minor_Version = 0;
	kV.OS_patch_Version = 0;


	hm = GetModuleHandle("knet.dll"); // Reverse load the knet.

	if (hm) {
		knet_GetKnetVersion = (KNET_PCSTR_VOID_FUNC) GetProcAddress(hm, "KGetKnetVersion");

		if (knet_GetKnetVersion) {
			strcpy(kV.verStr, knet_GetKnetVersion());
			char *p = strchr(kV.verStr, '.');
			if (p) {
				p++;
				sscanf(p, "%d.%d.%d.%d",
					&kV.Tester_Version,
					&kV.OS_major_Version,
					&kV.OS_minor_Version,
					&kV.OS_patch_Version);
			}

		}


		// Search for functions. Note: @ symbols are function mangles, we could do a lookup
		// within knet.dll to find the mangles dynamically, however they remain constant accross
		// all knet.dll's I have checked so just doing it the simple way.
		// to get the mangle. do the following from the command prompt :
		// dumpbin /EXPORT knet.dll
		// We only lookup mangles of non standard 1.8.x functions NOT loaded/listed by the knet.lib file as
		// declared in the EXPORTS section of the def file.
		//
		// I may come back later to this a do the lookup dynamically.

		// The following functions appear in knet.dll as of 1.8.x
		knet_SetDevice         = (KNET_VOID_PCSTR_FUNC) GetProcAddress(hm, "?KSetDevice@@YAXPBD@Z");
		knet_GetDevice         = (KNET_PCSTR_VOID_FUNC) GetProcAddress(hm, "?KGetDevice@@YAPBDXZ");
//		knet_GetKpjFile        = (KNET_PCSTR_VOID_FUNC) GetProcAddress(hm, "?KGetKpjFile@@YAPBDXZ");
//		knet_GetSitemapFile    = (KNET_PCSTR_VOID_FUNC) GetProcAddress(hm, "?KGetSitemapFile@@YAPBDXZ"); // This is in all releases...

		// The following functions appear in knet.dll as of 1.10.x
		knet_update_wafer_info = (KNET_VOID_VOID_FUNC)  GetProcAddress(hm, "?update_wafer_info@@YAXXZ");
		knet_GetKpjConfig      = (KNET_PCSTR_VOID_FUNC) GetProcAddress(hm, "?KGetKpjConfig@@YAPBDXZ");
		knet_GetKpjSelection   = (KNET_PCSTR_VOID_FUNC) GetProcAddress(hm, "?KGetKpjSelection@@YAPBDXZ");


		// The following functions appear in knet.dll as of 1.10.x, but can only be used as of 2.2.x due
		// to the requirements of di_control_app.exe, verifying this statement before making a switch
		// For 1.10.x releases this must be run in a seperate thread.
		if (kV.Tester_Version > 1) {
    		knet_GetCurrentFlow    = (KNET_INT_PSTR_FUNC)   GetProcAddress(hm, "?KGetCurrentFlow@@YAHPAD@Z");
			knet_SetCurrentFlow    = (KNET_INT_PCSTR_FUNC)  GetProcAddress(hm, "?KSetCurrentFlow@@YAHPBD@Z");
		}
		
		// The following functions appear in knet.dll as of 2.2.x
		knet_GetFPDutMask      = (KNET_DMASK_VOID_FUNC) GetProcAddress(hm, "?KGetFPDutMask@@YA?AUdut_tag@@XZ");
		// knet_GetFPDutMask      = (KNET_DMASK_VOID_FUNC) GetProcAddress(hm, "?KGetSystemDutMask@@YA?AUdut_tag@@XZ");

		knet_SendWaferMaskReady = (KNET_VOID_VOID_FUNC) GetProcAddress(hm, "?KSendWaferMaskReadyMsg@@YAXXZ");
		
	}
	else return false;

	if (loadVersion) memcpy(loadVersion, &kV, sizeof(kV));

	return true;
}

int k_compat_GetCurrentFlow(char *f)
{
	if (knet_GetCurrentFlow) return knet_GetCurrentFlow(f);
	else return K_OKAY;
}

int k_compat_SetCurrentFlow(char *f)
{
	if (knet_SetCurrentFlow) return knet_SetCurrentFlow(f);
	else return K_OKAY;
}


void k_compat_SetDevice(const char * pStr)
{
	if (knet_SetDevice) knet_SetDevice(pStr);
}

const char *k_compat_GetDevice(void)
{
	if (knet_GetDevice) return knet_GetDevice();

	return "";
}



bool k_compat_GetFPDutMask(_kph_dutMask & dMask, unsigned long lowMask, int dutsPerMod)
{
//	if (pDutMask) return false;

	if (knet_GetFPDutMask) {
		KPH_DUT_MASK& pdm = (KPH_DUT_MASK) knet_GetFPDutMask();
		dMask = pdm.dut_bits;
	}
	else {
		// Must add in duts per module here.
		if (dutsPerMod < 1) dutsPerMod = 1;

		if (dutsPerMod > 1) {
			int i, j, d;
			unsigned long m = 0x01;
			for (i = 0; i < 32; i++, m<<=1) {
				if (lowMask & m) {
					d = (i*dutsPerMod);
					for (j = 0; j < dutsPerMod; j++) dMask.set(d+j);
				}
			}
		}
		else dMask = lowMask;
	}


	return true;
}

bool k_compat_update_wafer_info(void)
{
	// Returns true if the funtion update_wafer_info is available and executed, else false.

	if (!knet_update_wafer_info) return false;

	knet_update_wafer_info();
	return true;
}


const char * k_compat_GetKpjConfig(void)
{
	static const char defReturn[] = "";

	if (knet_GetKpjConfig) return knet_GetKpjConfig();
	else return defReturn;
}

const char * k_compat_GetKpjSelection(void)
{
	static const char defReturn[] = "";

	if (knet_GetKpjSelection) return knet_GetKpjSelection();
	else return defReturn;
}

bool k_compat_SendWaferMaskReady(void)
{
	// Returns true if the funtion update_wafer_info is available and executed, else false.

	if (!knet_SendWaferMaskReady) return false;

	knet_SendWaferMaskReady();
	return true;
}


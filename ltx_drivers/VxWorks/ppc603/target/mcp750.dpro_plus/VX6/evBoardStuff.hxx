#include <vxWorks.h>
#include <stdio.h>

extern void evHugoReset();
extern void evHugoResetDMA(UINT32 adrc);
extern void evHugoSetDMA(UINT32 adrc, UINT32 datc , UINT32 start, UINT32 count);
extern void evHugoRMWStatus(UINT32 val);
extern void evHugoCLRStatus(UINT32 val);
extern void evHugoWStatus(UINT32 val);
extern void evHugoStatus();
extern void evHugoSetInterrupt();
extern void evHugoUpdateIP();
extern "C" { void evHugoSetPBreset(); }
extern "C" { char *evCreateRamDrive(char *Name, int NumBlocks); }
extern int evHugoDMA(int adrc, int datc, UINT32 offset, UINT32 size, UINT32 *data);
extern void evUpdateATA();

// actual function is located in dpro_lite/dsp_rcv_hw.cxx
extern void dspHugoProcessDMA(UINT32 val);
extern void dpro4HugoProcessDMA(UINT32 val);

extern int evLoadDPROMain(const char *file); 
extern "C" { int evRunDPROMain();  }
extern "C" { void   evDoDPROMain (); }

extern int evDoDPROMainId;

inline UINT32* evHUGOADDR(UINT32 offset) { return ((UINT32 *) (0x20000000ul + offset)); }
inline UINT32* evADRCADDR(UINT32 adrc, UINT32 offset) {
	return ((UINT32 *) ((offset & 0x000FFFFFul) | 0x20200000ul | (adrc << 16)));
}
inline UINT32 * evDATCADDR(UINT32 adrc, UINT32 datac, UINT32 offset) {
	return ((UINT32 *) (( offset & 0x000FFFFFul) | 0x20100000ul | (((adrc*2)+datac) << 16)));
}
inline UINT32 * evMMEMADDR(UINT32 adrc, UINT32 datac, UINT32 offset) {
	return ((UINT32 *) (( offset & 0x000FFFFFul) + (0x28000000 + (((adrc  * 2) + datac) * 0x1000000))));
}

#define evHUGO_STATUS_START	0x80000000
#define evHUGO_STATUS_ALIVE	0x40000000
#define evHUGO_STATUS_IN_FIFO	0x20000000
#define evHUGO_STATUS_DPROMAIN  0x10000000
#define evHUGO_STATUS_BP_ERROR	0x08000000
#define evHUGO_STATUS_INT_ERROR	0x04000000
#define evHUGO_STATUS_OVR_ERROR	0x02000000
#define evHUGO_STATUS_LD_ERROR	0x01000000
#define evHUGO_STATUS_LD_BUSY	0x00800000
#define evHUGO_STATUS_NOMAIN	0x00400000


#define evCMD_START	0x00000001
#define evCMD_MIDDLE	0x00000002
#define evCMD_END	0x00000003
#define evCMD_RUN	0x00000004

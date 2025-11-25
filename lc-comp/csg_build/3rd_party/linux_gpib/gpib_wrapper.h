#ifndef _LINUX_GPIB_WRAPPER_
#define _LINUX_GPIB_WRAPPER_
#include <unistd.h>
#include "ib.h"

enum GPIB_LIBRARY_TYPE {
    NATIONAL_INSTRUMENTS,
    LINUX_GPIB,
    INVALID
};

/* these are not used in the open-source library header file but are needed for the NI library */
#define ELCK 21  /* Address or board is locked.             */
#define EARM 22  /* The ibnotify Callback failed to rearm   */
#define EHDL 23  /* The input handle is invalid             */
#define EWIP 26  /* Wait already in progress on input ud    */
#define ERST 27  /* The event notification was cancelled    */
                 /* due to a reset of the interface         */
#define EPWR 28  /* The system or board has lost power or   */
                 /* gone to standby                         */
#define WCFG 24  /* Configuration warning                   */


GPIB_LIBRARY_TYPE checkForGpibLibrary();

#ifdef __cplusplus
extern "C" {
#endif

int ibfind(char *);
typedef int (*ibfind_func_type)(char *);
void AllSPoll(int, const Addr4882_t [], short []);
typedef void (*AllSPoll_func_type)(int, const Addr4882_t [], short []);
void AllSpoll(int, const Addr4882_t [], short []);
typedef void (*AllSpoll_func_type)(int, const Addr4882_t [], short []);
void DevClear(int, Addr4882_t);
typedef void (*DevClear_func_type)(int, Addr4882_t);
void DevClearList(int, const Addr4882_t []);
typedef void (*DevClearList_func_type)(int, const Addr4882_t []);
void EnableLocal(int, const Addr4882_t []);
typedef void (*EnableLocal_func_type)(int, const Addr4882_t []);
void EnableRemote(int, const Addr4882_t[]);
typedef void (*EnableRemote_func_type)(int, const Addr4882_t[]);
void FindLstn(int, const Addr4882_t[], Addr4882_t[], int);
typedef void (*FindLstn_func_type)(int, const Addr4882_t[], Addr4882_t[], int);
void FindRQS(int, const Addr4882_t[], short *);
typedef void (*FindRQS_func_type)(int, const Addr4882_t[], short *);
void PassControl(int, Addr4882_t);
typedef void (*PassControl_func_type)(int, Addr4882_t);
void PPoll(int, short *);
typedef void (*PPoll_func_type)(int, short *);
void PPollConfig(int, Addr4882_t, int, int);
typedef void (*PPollConfig_func_type)(int, Addr4882_t, int, int);
void PPollUnconfig(int, const Addr4882_t[]);
typedef void (*PPollUnconfig_func_type)(int, const Addr4882_t[]);
void RcvRespMsg(int, void *, long, int);
typedef void (*RcvRespMsg_func_type)(int, void *, long, int);
void ReadStatusByte(int, Addr4882_t, short *);
typedef void (*ReadStatusByte_func_type)(int, Addr4882_t, short *);
void Receive(int, Addr4882_t, void *, long, int);
typedef void (*Receive_func_type)(int, Addr4882_t, void *, long, int);
void ReceiveSetup(int, Addr4882_t);
typedef void (*ReceiveSetup_func_type)(int, Addr4882_t);
void ResetSys(int, const Addr4882_t[]);
typedef void (*ResetSys_func_type)(int, const Addr4882_t[]);
void Send(int, Addr4882_t, const void *, long, int);
typedef void (*Send_func_type)(int, Addr4882_t, const void *, long, int);
void SendCmds(int, const void *, long);
typedef void (*SendCmds_func_type)(int, const void *, long);
void SendDataBytes(int, const void *, long, int);
typedef void (*SendDataBytes_func_type)(int, const void *, long, int);
void SendIFC(int);
typedef void (*SendIFC_func_type)(int);
void SendLLO(int);
typedef void (*SendLLO_func_type)(int);
void SendList(int, const Addr4882_t [], const void *, long, int);
typedef void (*SendList_func_type)(int, const Addr4882_t [], const void *, long, int);
void SendSetup(int, const Addr4882_t[]);
typedef void (*SendSetup_func_type)(int, const Addr4882_t[]);
void SetRWLS(int, const Addr4882_t[]);
typedef void (*SetRWLS_func_type)(int, const Addr4882_t[]);
void TestSRQ(int, short *);
typedef void (*TestSRQ_func_type)(int, short *);
void TestSys(int, const Addr4882_t [], short []);
typedef void (*TestSys_func_type)(int, const Addr4882_t [], short []);
int ThreadIbsta();
typedef int (*ThreadIbsta_func_type)();
int ThreadIberr();
typedef int (*ThreadIberr_func_type)();
int ThreadIbcnt();
typedef int (*ThreadIbcnt_func_type)();
long ThreadIbcntl();
typedef long (*ThreadIbcntl_func_type)();
int AsyncIbsta();
typedef int (*AsyncIbsta_func_type)();
int AsyncIberr();
typedef int (*AsyncIberr_func_type)();
int AsyncIbcnt();
typedef int (*AsyncIbcnt_func_type)();
long AsyncIbcntl();
typedef long (*AsyncIbcntl_func_type)();
void Trigger(int, Addr4882_t);
typedef void (*Trigger_func_type)(int, Addr4882_t);
void TriggerList(int, const Addr4882_t []);
typedef void (*TriggerList_func_type)(int, const Addr4882_t []);
void WaitSRQ(int, short *);
typedef void (*WaitSRQ_func_type)(int, short *);
int ibask(int, int, int *);
typedef int (*ibask_func_type)(int, int, int *);
int ibbna(int, char *);
typedef int (*ibbna_func_type)(int, char *);
int ibcac(int,int);
typedef int (*ibcac_func_type)(int, int);
int ibclr(int);
typedef int (*ibclr_func_type)(int);
int ibcmd(int, const void *, long);
typedef int (*ibcmd_func_type)(int, const void *, long);
int ibcmda(int, const void *, long);
typedef int (*ibcmda_func_type)(int, const void *, long);
int ibconfig(int, int, int);
typedef int (*ibconfig_func_type)(int, int, int);
int ibdev(int, int, int, int, int, int);
typedef int (*ibdev_func_type)(int, int, int, int, int, int);
int ibdma(int, int);
typedef int (*ibdma_func_type)(int, int);
int ibeot(int, int);
typedef int (*ibeot_func_type)(int, int);
int ibeos(int, int);
typedef int (*ibeos_func_type)(int, int);
int ibevent(int, short *);
typedef int (*ibevent_func_type)(int, short *);
int ibgts(int, int);
typedef int (*ibgts_func_type)(int, int);
int ibist(int, int);
typedef int (*ibist_func_type)(int, int);
int iblines(int, short *);
typedef int (*iblines_func_type)(int, short*);
int ibln(int, int, int, short *);
typedef int (*ibln_func_type)(int, int, int, short *);
int ibloc(int);
typedef int (*ibloc_func_type)(int);
int ibonl(int, int);
typedef int (*ibonl_func_type)(int, int);
int ibpad(int, int);
typedef int (*ibpad_func_type)(int, int);
int ibpct(int);
typedef int (*ibpct_func_type)(int);
int ibppc(int, int);
typedef int (*ibppc_func_type)(int, int);
int ibrd(int, void *, long);
typedef int (*ibrd_func_type)(int, void *, long);
int ibrda(int, void *, long);
typedef int (*ibrda_func_type)(int, void *, long);
int ibrdf(int, const char *);
typedef int (*ibrdf_func_type)(int, const char *);
int ibrpp(int, char *);
typedef int (*ibrpp_func_type)(int, char *);
int ibrsc(int, int);
typedef int (*ibrsc_func_type)(int, int);
int ibrsp(int, char *);
typedef int (*ibrsp_func_type)(int, char *);
int ibrsv(int, int);
typedef int (*ibrsv_func_type)(int, int);
int ibsad(int, int);
typedef int (*ibsad_func_type)(int, int);
int ibsic(int);
typedef int (*ibsic_func_type)(int);
int ibspb(int, short *);
typedef int (*ibspb_func_type)(int, short *);
int ibsre(int, int);
typedef int (*ibsre_func_type)(int, int);
int ibstop(int);
typedef int (*ibstop_func_type)(int);
int ibtmo(int, int);
typedef int (*ibtmo_func_type)(int, int);
int ibtrg(int);
typedef int (*ibtrg_func_type)(int);
void ibvers(char **);
typedef void (*ibvers_func_type)(char **);
int ibwait(int, int);
typedef int (*ibwait_func_type)(int, int);
int ibwrt(int, const void *, long);
typedef int (*ibwrt_func_type)(int, const void *, long);
int ibwrta(int, const void *, long);
typedef int (*ibwrta_func_type)(int, const void *, long);
int ibwrtf(int, const char *);
typedef int (*ibwrtf_func_type)(int, const char *);

#ifdef __cplusplus
}
#endif

class GpibLoad {
public:

    ~GpibLoad();
    static GpibLoad &getInstance(const GPIB_LIBRARY_TYPE);
    void *getHandle();
    bool isValid();
private:
    explicit GpibLoad(GPIB_LIBRARY_TYPE);
    void *_handle;
    bool _valid;
};

#endif

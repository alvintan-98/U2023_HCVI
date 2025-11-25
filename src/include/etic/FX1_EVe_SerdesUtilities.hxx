/**********************************************************************
     Created:
     Module:    FX1_EVe_SerdesUtilities.hxx
     Description:
     History:
***********************************************************************/
#ifdef TPA
#include <rtts_stubs.h>
#include <reg_exceptions.h>
#include "tr_hsio_typedefs.h"
#include "stdio.h"
#include "Pgid.hxx"
#include "bitset"
#include "vector"
#include "utl_PinML.h"
#include <map>
#include <vector>
#include <iterator>
#endif

#if TPA

/* ***************************************************************************** */
/* HSIO HW driver functions
 * ***************************************************************************** */
enum HSIO_SDRAM_TYPE {
    HSIO_SDRAM_DRV = 1,
    HSIO_SDRAM_CMP,
    HSIO_SDRAM_ACQ
};


//This functions are used for DCV interface
void loadTxBramByTch(const int tChannel, int32 val, int32 addr = -1);
void loadRxBramByTch(const int tChannel, int32 val, int32 addr = -1);
void configSdramByTch(const int tCh, HSIO_SDRAM_TYPE mode, int32 addr);
void loadSdramByTch(const int tCh, int32 val, int32 addr = -1);

//Load memmory HW drivers
void loadTxBram(const EV_Pgid& pgid, int32 data, int32 addr =-1, int site=-1);
void loadRxBram(const EV_Pgid& pgid, int32 data, int32 addr =-1, int site=-1);

void configSdram (const EV_Pgid& pgid, int addr, HSIO_SDRAM_TYPE mode);
void configTxSdram (const EV_Pgid& pgid, int addr);
void configRxAcqSdram (const EV_Pgid& pgid, int addr, int acqSize);
void configRxCmpSdram (const EV_Pgid& pgid, int addr);

void loadSdram( const EV_Pgid& pgid, int32 data, int32 addr,int site=-1 );
void loadSdramPerActiveSites( const EV_Pgid& pgid, int32 value, int32 addr);

void copySdramWaveform(const EV_Pgid& pgid, int srcAddr, unsigned32 dataSize, int destAddr);
void copyTxFromSdramToBram( const EV_Pgid& pgid, int srcAddr, unsigned32 dataSize, int destAddr);
void copyRxFromSdramToBram( const EV_Pgid& pgid, int srcAddr, unsigned32 dataSize, int destAddr);

//TX sequencer functions
void loadTxSegDefRam(const EV_Pgid& pgid, int addr, int segLength, int segPtr,
         bool outOfBand, bool jitter, bool replicate, int dataSrcSel);
void loadTxSegOrdRam(const EV_Pgid& pgid,int addr, int repCount, bool lastSeg, int segDefAddr);
void loadTxDataSrcRam(const EV_Pgid& pgid, int addr, int dataSrc);
void setTxIdleSymbol(const EV_Pgid& pgid, int idle_sym = 0x00);
bool setupTxJitterTableIfNotAlready (const EV_Pgid& pgid, char *err_msg);

//RX sequencer functions
void loadRxSegOrdRam(const EV_Pgid& pgid,int addr, int repCount, bool lastSeg, int segDefAddr);
void loadRxSegDefRam(const EV_Pgid& pgid, int addr, int segLength, int segPtr,
         int dataSrcSel, int matchSelect, bool syncSearch,
         bool compAcqEnable, bool track, bool decimate);


void setTxSeqVars(const EV_Pgid& pgid, int addr, int rep_rate, ev_RTLS_serdes_disparity disparity);
void setRxSeqVars(const EV_Pgid& pgid, int addr, int dec_rate, ev_RTLS_serdes_disparity disparity);

bool StartTxSequence (const EV_Pgid& pgid, bool triggered, char *err_msg);
bool StartRxAcqSequence (const EV_Pgid& pgid, bool triggered, char *err_msg);

bool StopSequences (const EV_Pgid& pgid, char *err_msg);

bool getRxLaunchStatus(const EV_Pgid& pgid);
bool getTxLaunchStatus(const EV_Pgid& pgid);

void setMatchKeyData(const EV_Pgid& pgid, int numKeys,
         const unsigned32 *KeyDataLower, const unsigned32 *KeyDataUpper,
         const unsigned32 *KeyMaskLower, const unsigned32 *KeyMaskUpper);

void writeHsioReg( reg_names reg_name, int format, const EV_Pgid& pgid, int32 value, int site =-1);

bool pollHsioForState (reg_names reg, int chnl, int mask, int state, double timeout = 0.4); // default to 400ms timeout

#endif // #if define(TPA)

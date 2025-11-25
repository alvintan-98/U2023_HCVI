/**********************************************************************
     Created:
     Module:    FX1_EVe_SerdesUtilities.cxx
     Description:
     History:
***********************************************************************/

#ifdef TPA

#include <etic/FX1_EVe_SerdesUtilities.hxx>
#include <tr_hsio_reg_bit_values.h>
#include <ev_HsioTiming.hxx>
#include <math.h>
#include "include/evHsioIterators.hxx"

// Temp. Hack, Niraj : DCV / Calibration group needs to identify what they needs to do
extern int UTL_GetFirstHsioResource ();
#define HSIOTX1P (UTL_GetFirstHsioResource ())

void copySdramWaveform( const EV_Pgid& pgid, int srcAddr, unsigned32 dataSize, int destAddr)
{
    int tch = TR_NULL_PIN;
    int32 value = 0;
    //we need to add also for RX pins in future
    evHsioIterator HsioChanIter(pgid.GetGroupIndex(), evHsioIterator::ev_hsio_chan_grp_2_tx);
    int32* pData = new int32[dataSize];

    while( (tch = HsioChanIter.Next()) != TR_NULL_PIN )
    {                     
        evReg.Write(SSDRIX, tch, srcAddr);
        for( int i=0; i < dataSize; ++i )
        {   
            pData[i] = evReg.Read(SSDRDA, tch);      
        }              
        evReg.Write(SSDRIX, tch, destAddr);
        for( int j=0; j < dataSize; ++j )
        {
            evReg.Write(SSDRDA, tch, pData[j]);
        }
    }    
    delete [] pData;
}


//-----------------------------------------------------------------------
// Load the TX segment def ram
//-----------------------------------------------------------------------
void loadTxBramByTch(const int tCh, int32 val,int32 addr)
{
    if( addr > -1 )
        evReg.Write( STXBRIX, tCh, addr);

    evReg.Write( STXBRD, tCh, val);
}

void loadRxBramByTch(const int tCh, int32 val,int32 addr )
{
    if(addr > -1)
        evReg.Write( SRXBRIX, tCh, addr);

    evReg.Write( SRXBRD, tCh, val);
}

void loadSdramByTch( const int tCh, int32 val,int32 addr)
{
    if(addr> -1)
        evReg.Write( SSDRIX, tCh, addr);

    evReg.Write( SSDRDA, tCh, val);
}

void configSdramByTch(const int tCh, HSIO_SDRAM_TYPE mode, int32 addr )
{
    int ModeWriteEnable = 0x08;
    int CompAcqWriteEnable = 0x20;
    int size = 0x4000000; //SDRAM size, 64M symb per channel???

    switch(mode){
        case HSIO_SDRAM_DRV:
          // Configure the SDRAM for TX DRIVE
          evReg.Write( SSDRCSR, tCh, (mode << 1) |  ModeWriteEnable);
          // Set the start addr of the TX in SDRAM
          evReg.Write( SSDRTXSA, tCh, addr);
        break;

        case HSIO_SDRAM_CMP:
            // RX Compare
            evReg.Write( SRXDPCTL, tCh, CompAcqWriteEnable | 0x00);
            // Configure the SDRAM for compare
            evReg.Write( SSDRCSR, tCh, (mode << 1) |  ModeWriteEnable);
            // Set the start address for SDRAM compare data
            evReg.Write( SSDRCMPSA, tCh, addr);
              break;
        
        case HSIO_SDRAM_ACQ:
            // RX Acquire
            evReg.Write( SRXDPCTL, tCh, CompAcqWriteEnable | 0x02); // set data path control to sdram acquire mode, F004
            // Configure the SDRAM for acquire
            evReg.Write( SSDRCSR, tCh, (mode << 1) |  ModeWriteEnable);
            // Set the start address for SDRAM acquire data.
            evReg.Write( SACQSA, tCh, addr);
            // Set the acquire size limit. This controls how much of
            // the SDRAM will be used before acquisition is halted.
            // Set to SDRAM size for now.
            evReg.Write( SACQSZE, tCh, size);
        break;
        
        default:
        break;
    }
}

//-----------------------------------------------------------------------
// Load the TX segment def ram
//-----------------------------------------------------------------------
void loadTxBram(const EV_Pgid& pgid, int32 val, int32 addr, int site)
{
    if( addr > -1 )
        writeHsioReg(STXBRIX, 4, pgid, addr, site);

    writeHsioReg( STXBRD, 4, pgid, val, site );

}

//-----------------------------------------------------------------------
// Load the RX segment def ram
//-----------------------------------------------------------------------
void loadRxBram(const EV_Pgid& pgid, int32 val, int32 addr,int site)
{
    if( addr > -1 )
        writeHsioReg(SRXBRIX, 4, pgid, addr, site);

    writeHsioReg( SRXBRD, 4, pgid, val, site );
}

//-----------------------------------------------------------------------
// Load SDRAM
//-----------------------------------------------------------------------

void loadSdram( const EV_Pgid& pgid, int32 value, int32 addr,int site )
{
    if( site > -1 )
    {
        TPAPinIterator pin_iter( pgid );
        int pin;
        evPin tPin;
        int32 tChan;
        bool channels[EV_NUM_HSIO_PINS/4];
        memset( channels, 0, sizeof(channels) );
        while( ( pin = pin_iter.Next () ) != TR_NULL_PIN )
        {
            tPin.Set(pin);           
            tChan = tPin.MapToTestCh(site);
            int idx = (tChan - HSIOTX1P) / 4;
            if( (idx >= 0 ) && (idx <= (EV_NUM_HSIO_PINS/4)) && (channels[idx] == false) )
            {
               //reset index after autoincrementation to force writing in the same address
               evReg.Write( SSDRIX, tChan, addr );
               evReg.Write( SSDRDA, tChan, value);
               channels[idx] =  true;
            }
        } 
      }      
      else
      {
          loadSdramPerActiveSites(pgid, value, addr);
      }
}

void loadSdramPerActiveSites( const EV_Pgid& pgid, int32 value, int32 addr)
{
    int chnl = TR_NULL_PIN;
    evHsioIterator* pIter = 0;   
    evHsioIterator txIter(pgid, evHsioIterator::ev_hsio_chan_grp_2_tx);
    chnl = txIter.Start();
    
    if ( chnl != TR_NULL_PIN )
    {
      //pgid referes to TX pins
      pIter = &txIter;      
    }
    else
    { 
      //pgid referes to RX pins
      evHsioIterator rxIter(pgid, evHsioIterator::ev_hsio_chan_grp_2_rx);
      chnl = rxIter.Start();
      pIter = &rxIter;
    }              
    do
    {
       evReg.Write( SSDRIX, chnl, addr );
       evReg.Write( SSDRDA, chnl, value);
       
    }while( (chnl = pIter->Next ()) != TR_NULL_PIN );    
}

//-----------------------------------------------------------------------
// Load the TX segment def ram
//-----------------------------------------------------------------------
void loadTxSegDefRam( const EV_Pgid& pgid, int addr, int segLength,
          int segPtr, bool outOfBand, bool jitter, bool replicate, int dataSrcSel )
{
    writeHsioReg(STXSLIX, 16, pgid, addr);  // Index (addr of data write for seg length), F016
    writeHsioReg(STXSAIX, 16, pgid, addr);  // Index (addr of data write for seg attribute), F016
    writeHsioReg(STXSPIX, 4, pgid, addr); // Index (addr of data write for seg index ptr), F004

    //Segment length must be a multiple of 40 vectors.
    writeHsioReg(STXSLDA, 16, pgid, segLength); // length of the segment measured in symbols (10 ui), F016
    writeHsioReg(STXSPDA, 4, pgid, segPtr); // segment index pointer ram,  F004

    int data = (outOfBand & 0x01)      | 0x02;  // SD_TX_OOB
    data |= ((dataSrcSel & 0x0F) << 2) | 0x40;  // SD_TX_DATA_SRC_SEL
    data |= (jitter << 7)              | 0x100; // SD_TX_JITTER_ENABLE
    data |= (replicate << 9)           | 0x400; // SD_TX_REPLICATE

    /* There are two other boolean bit fields for STXSADA:
       enablePatternLog and enableJitter.
       These modes will be controlled elsewhere.
    */
    writeHsioReg(STXSADA, 16, pgid, data);
}

//-----------------------------------------------------------------------
// Load the TX segment order ram
//-----------------------------------------------------------------------
void loadTxSegOrdRam( const EV_Pgid& pgid, int addr, int repCount, bool lastSeg, int segDefAddr )
{
    writeHsioReg(STXSOIX, 16, pgid, addr);   // Index (starting addr of data write)

    // repCount = how many times to repeat segment.
    // lastSeg =  is this the last segment in sequence?
    // segDefAddr = address of the segment to run.

    int data = (segDefAddr & 0x3FF)         | 0x400;      //SD_TX_SEGDEF_ADDR
    data |= ((lastSeg << 11) & 0x800)       | 0x1000;     //SD_TX_LAST_SEGMENT
    data |= ((repCount << 13) & 0x1FFFE000)   | 0x20000000; //SD_TX_SEG_RPT_CNT
    writeHsioReg(STXSODA, 16, pgid, data);
}

//-----------------------------------------------------------------------
// Load the data source ram
//-----------------------------------------------------------------------
void loadTxDataSrcRam( const EV_Pgid& pgid, int addr, int dataSrc )
{
    // TX Data SRC Index
    writeHsioReg(STXDSRCIX,4, pgid,  addr);
    int data = dataSrc & 0x0F;
    writeHsioReg(STXDSRCDA,4, pgid, data);
}

//-----------------------------------------------------------------------
// Load the RX segment order ram
//-----------------------------------------------------------------------
void loadRxSegOrdRam( const EV_Pgid& pgid,int addr, int repCount, bool lastSeg, int segDefAddr )
{
    /* repCount - how many times to repeat segment.
       lastSeg - is this the last segment in sequence?
       segDefAddr - address of the segment to run.
    */
    writeHsioReg(SRXSOIX, 4, pgid, addr);   // Index (starting addr of data write)

    int data = (segDefAddr & 0x3FF)     | 0x400;      //SD_RX_SEGDEF_ADDR
    data |= ((lastSeg << 11) & 0x800)     | 0x1000;     //SD_RX_LAST_SEGMENT
    data |= ((repCount << 13) & 0x1FFFE000) | 0x20000000;   //SD_RX_SEG_RPT_CNT

    writeHsioReg(SRXSODA, 4, pgid, data);
}

//-----------------------------------------------------------------------
// Load the RX segment definition rams
//-----------------------------------------------------------------------
void loadRxSegDefRam( const EV_Pgid& pgid, int addr, int segLength, int segPtr,
                      int dataSrcSel, int matchSelect, bool syncSearch,
                      bool compAcqEnable, bool track, bool decimate )
{
    // Set the RX sequencer index values
    writeHsioReg(SRXSLIX, 4, pgid, addr);   // (addr of data write for seg length),F004
    writeHsioReg(SRXSAIX, 4, pgid, addr);   // (addr of data write for seg attribute),F004
    writeHsioReg(SRXSPIX, 4, pgid, addr);   // (addr of data write for seg index ptr),F004

    // Segment length must be a multiple of 40 vectors.
    // Set the RX sequence length and pointer data
    writeHsioReg(SRXSLDA, 4, pgid, segLength); // segment length, in symbols (10 ui)., F004
    writeHsioReg(SRXSPDA,4, pgid, segPtr);     // segment index pointer ram, FMT004

    bool matchSearch = (matchSelect == -1) ? false : true;

    int data = compAcqEnable | 0x02;        // SD_RX_COMPACQ
    data |= ((dataSrcSel & 0x0F) << 2) | 0x40;      // SD_RX_DATA_SRC
    data |= (matchSearch << 7) | 0x100;       // SD_RX_MATCH_SEARCH
    data |= (syncSearch << 9) | 0x400;        // SD_RX_SYNC_SEARCH
    data |= ((matchSelect & 0x03) << 11) | 0x2000;  // SD_RX_MCH_KEY_SEL
    data |= (decimate << 18) | 0x80000;             // SD_RX_DECIMATE

    // Tracking sequencer needs track and decimate info, only track programmed for now.
    data |= (track << 21) | 0x00800000;
    data |= (decimate << 18) | 0x00080000;

    writeHsioReg(SRXSADA,4, pgid, data);
}

//-----------------------------------------------------------------------
// Configure the SDRAM for TX. RxAcq, or RxCmp
//-----------------------------------------------------------------------
void configSdram ( const EV_Pgid& pgid, int addr, HSIO_SDRAM_TYPE mode )
{
    static const unsigned32 acqSize = 0x4000000; // 64M symbols for now, should be passed in.

    if (mode == HSIO_SDRAM_DRV) configTxSdram (pgid, addr);
    if (mode == HSIO_SDRAM_ACQ) configRxAcqSdram (pgid, addr, acqSize);
    if (mode == HSIO_SDRAM_CMP) configRxCmpSdram (pgid, addr);

} // configSdram ()

//-----------------------------------------------------------------------
// Configure the SDRAM for TX
//-----------------------------------------------------------------------
void configTxSdram ( const EV_Pgid& pgid, int addr )
{
    int chnl = TR_NULL_PIN;

    evHsioIterator Loop (pgid, evHsioIterator::ev_hsio_chan_grp_16_tx);  // fmt016, one write per HSIO Lapis
    while ((chnl = Loop.Next ()) != TR_NULL_PIN) {

        // Configure the SDRAM for TX DRIVE
        evReg.Write(SSDRCSR, chnl, EVr_SERDES_SDRAM_TX_MODE);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "configTxSdram - Write (   SSDRCSR, %5d, 0x%08x)", chnl, EVr_SERDES_SDRAM_TX_MODE);
        // Set the start addr of the TX in SDRAM
        evReg.Write(SSDRTXSA, chnl, addr);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "configTxSdram - Write (  SSDRTXSA, %5d, 0x%08x)", chnl, addr);

    }
} // configTxSdram ()

//-----------------------------------------------------------------------
// Configure the SDRAM for RX Acquire
//-----------------------------------------------------------------------
void configRxAcqSdram ( const EV_Pgid& pgid, int addr, int acqSize)
{
    int chnl = TR_NULL_PIN;

    evHsioIterator Loop (pgid, evHsioIterator::ev_hsio_chan_grp_4_rx);  // fmt04, four writes per HSIO Lapis
    while ((chnl = Loop.Next ()) != TR_NULL_PIN) {

        // RX Acquire
        evReg.Write(SRXDPCTL, chnl, EVr_SERDES_RX_SDRAM_ACQ_MODE);  // set data path control to sdram acquire mode, F004
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "configRxAcqSdram - Write (  SRXDPCTL, %5d, 0x%08x)", chnl, EVr_SERDES_RX_SDRAM_ACQ_MODE);
        // Configure the SDRAM for acquire
        evReg.Write(SSDRCSR, chnl, EVr_SERDES_SDRAM_ACQ_MODE);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "configRxAcqSdram - Write (   SSDRCSR, %5d, 0x%08x)", chnl, EVr_SERDES_SDRAM_ACQ_MODE);
        // Set the start address for SDRAM acquire data.
        evReg.Write(SACQSA, chnl, addr);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "configRxAcqSdram - Write (    SACQSA, %5d, 0x%08x)", chnl, addr);
        // Set the acquire size limit. This controls how much of
        // the SDRAM will be used before acquisition is halted.
        // Set to SDRAM size for now.
        evReg.Write(SACQSZE, chnl, acqSize);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "configRxAcqSdram - Write (   SACQSZE, %5d, 0x%08x)", chnl, acqSize);

    }
} // configRxAcqSdram ()

//-----------------------------------------------------------------------
// Configure the SDRAM for RX Compare
//-----------------------------------------------------------------------
void configRxCmpSdram ( const EV_Pgid& pgid, int addr )
{
    int chnl = TR_NULL_PIN;

    evHsioIterator Loop (pgid, evHsioIterator::ev_hsio_chan_grp_4_rx);  // fmt04, four writes per HSIO Lapis
    while ((chnl = Loop.Next ()) != TR_NULL_PIN) {

        // RX Compare
        evReg.Write(SRXDPCTL, chnl, EVr_SERDES_RX_COMPARE_MODE);  // set data path control to compare mode,F004
        // Configure the SDRAM for compare
        evReg.Write(SSDRCSR, chnl, EVr_SERDES_SDRAM_CMP_MODE);
        // Set the start address for SDRAM compare data
        evReg.Write(SSDRCMPSA, chnl, addr);

    }
} // configRxCmpSdram ()

// Set start address & replication rate
void setTxSeqVars ( const EV_Pgid& pgid, int addr, int rep_rate, ev_RTLS_serdes_disparity disparity )
{
    int chnl = TR_NULL_PIN;
    // Step 1 : Write FMT016 registers (STXSOSTADR - addr, STREPDECRT - rep_rate)
    evHsioIterator Loop (pgid, evHsioIterator::ev_hsio_chan_grp_16_tx);  // fmt016, one write per HSIO Lapis
    while ((chnl = Loop.Next ()) != TR_NULL_PIN) {
        // Define which TX pattern sequence to start
        evReg.Write(STXSOSTADR, chnl, addr);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setTxSeqVars - Write (STXSOSTADR, %5d, 0x%08x)", chnl, addr);
        // Set the SD TX replication rate
        evReg.Write(STREPDECRT, chnl, rep_rate);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setTxSeqVars - Write (STREPDECRT, %5d, 0x%08x)", chnl, rep_rate);
    } // while ((chnl = Loop.Next ()) != TR_NULL_PIN)
    // Step 2 : Write FMT004 registers (STXDPCTL - disparity)
    unsigned32 reg_STXDPCTL_value = (disparity != EV_SERDES_DISPARITY_NONE) ? EVr_SERDES_TX_TRANSLATE_DISPARITY_ON : EVr_SERDES_TX_TRANSLATE_DISPARITY_OFF;
    evHsioIterator Loop4 (pgid, evHsioIterator::ev_hsio_chan_grp_4_tx);  // fmt004, one write per HSIO TX Lane
    while ((chnl = Loop4.Next ()) != TR_NULL_PIN) {
        // Define which TX disparity control
        evReg.Write(STXDPCTL, chnl, reg_STXDPCTL_value);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setTxSeqVars - Write (STXDPCTL, %5d, 0x%08x)", chnl, reg_STXDPCTL_value);
    } // while ((chnl = Loop4.Next ()) != TR_NULL_PIN)
} // setTxSeqVars ()

// Set start address & decimation rate
void setRxSeqVars ( const EV_Pgid& pgid, int addr, int dec_rate, ev_RTLS_serdes_disparity disparity )
{
    int chnl = TR_NULL_PIN;
    // Step 1 : Write FMT016 registers (SRXSOSTADR - addr, SRREPDECRT - dec_rate)
    evHsioIterator Loop (pgid, evHsioIterator::ev_hsio_chan_grp_16_rx);  // fmt016, one write per HSIO Lapis
    while ((chnl = Loop.Next ()) != TR_NULL_PIN) {
        // Define which RX pattern sequence to start
        evReg.Write(SRXSOSTADR, chnl, addr);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setRxSeqVars - Write (SRXSOSTADR, %5d, 0x%08x)", chnl, addr);
        // Set the SD RX replication rate
        evReg.Write(SRREPDECRT, chnl, dec_rate);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setRxSeqVars - Write (SRREPDECRT, %5d, 0x%08x)", chnl, dec_rate);
    } // while ((chnl = Loop.Next ()) != TR_NULL_PIN)
    // Step 2 : Write FMT004 registers (SRXDPCTL - disparity)
    unsigned32 reg_SRXDPCTL_value = (disparity != EV_SERDES_DISPARITY_NONE) ? EVr_SERDES_RX_TRANSLATE_DISPARITY_ON : EVr_SERDES_RX_TRANSLATE_DISPARITY_OFF;
    evHsioIterator Loop4 (pgid, evHsioIterator::ev_hsio_chan_grp_4_rx);  // fmt004, one write per HSIO RX Lane
    while ((chnl = Loop4.Next ()) != TR_NULL_PIN) {
        // Define which RX disparity control
        evReg.Write(SRXDPCTL, chnl, reg_SRXDPCTL_value);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setRxSeqVars - Write (SRXDPCTL, %5d, 0x%08x)", chnl, reg_SRXDPCTL_value);
    } // while ((chnl = Loop4.Next ()) != TR_NULL_PIN)
} // setRxSeqVars ()


bool StartTxSequence ( const EV_Pgid& pgid, bool triggered , char *err_msg)
{
    bool status = true;
    int chnl = TR_NULL_PIN;

    unsigned32 data_SLNCHCTL[EV_HSIO_MAX_SD_NUM];
    memset (data_SLNCHCTL, 0, sizeof (data_SLNCHCTL));
    evHsioIterator Loop_2_tx (pgid, evHsioIterator::ev_hsio_chan_grp_2_tx);  // fmt002, one per TX P/N channel
    while ((chnl = Loop_2_tx.Next ()) != TR_NULL_PIN) {
        int hsio_normal_channel_index = HSIO_MAP_TO_NORMAL_CH (chnl);
        int hsio_sd_index = hsio_normal_channel_index / EV_HSIO_CHANNELS_PER_SD;
        int hsio_tx_channel_index_on_sd = ((hsio_normal_channel_index & ~0x3) % EV_HSIO_CHANNELS_PER_SD) / EV_HSIO_CHANNELS_PER_LANE;
	int data = (0x3 << ((hsio_tx_channel_index_on_sd * 2) + EVr_SERDES_SLNCHCTL_CHNL_SELECT_OFFSET));
	data_SLNCHCTL[hsio_sd_index] |= data;
    } // while ((chnl = Loop_2_tx.Next ()) != TR_NULL_PIN)

    evHsioIterator Loop (pgid, evHsioIterator::ev_hsio_chan_grp_16_tx);  // fmt016, one write per HSIO Lapis
    while ((chnl = Loop.Next ()) != TR_NULL_PIN) {

        if (pollHsioForState (BPEST, chnl, EVr_BIBB_SD_BUSY, 0)) {
            TR_DEBUG0(EV_HSIO_LOAD_SEQUENCE, BIT_2, 0, "StartTxSequence - SD is busy #1");
	    sprintf(err_msg, "Failed to start TX sequence. SDRam is busy for channel %d.", chnl);
            status = false;
        }

        // enable the TX channels which are active for current SD (based on active site)
        int hsio_normal_channel_index = HSIO_MAP_TO_NORMAL_CH (chnl);
        int hsio_sd_index = hsio_normal_channel_index / EV_HSIO_CHANNELS_PER_SD;
        evReg.Write(SLNCHCTL, chnl, data_SLNCHCTL[hsio_sd_index]);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "StartTxSequence - Write (  SLNCHCTL, %5d, 0x%08x)", chnl, data_SLNCHCTL[hsio_sd_index]);

        // prime the SD SDRAM fifo (not needed but safe for bram use model)
        evReg.Write(SSDRCSR, chnl, EVr_SERDES_SDRAM_PRIME);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "StartTxSequence - Write (  SLNCHCTL, %5d, 0x%08x)", chnl, EVr_SERDES_SDRAM_PRIME);
        if (pollHsioForState (BPEST, chnl, EVr_BIBB_SD_BUSY, 0)) {
            TR_DEBUG0(EV_HSIO_LOAD_SEQUENCE, BIT_2, 0, "StartTxSequence - SD is busy #2");
	    sprintf(err_msg, "Failed to start TX sequence. SDRam is busy for channel %d.", chnl);
            status = false;
        }

        // If not triggered start, do the CPU start
        if(!triggered) {
            // start these pins NOW
            evReg.Write(SLNCHCTL, chnl, EVr_SERDES_SLNCHCTL_TX_LAUNCH_CPU);
	    TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "StartTxSequence - Write (  SLNCHCTL, %5d, 0x%08x)", chnl, EVr_SERDES_SLNCHCTL_TX_LAUNCH_CPU);
        } // if(!triggered)
	else {
            // start these pins on next triggered event
            evReg.Write(SLNCHCTL, chnl, EVr_SERDES_SLNCHCTL_TX_LAUNCH_TRIGGER);
	    TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "StartTxSequence - Write (  SLNCHCTL, %5d, 0x%08x)", chnl, EVr_SERDES_SLNCHCTL_TX_LAUNCH_TRIGGER);
	} // else part of if(!triggered)

    } // while ((chnl = Loop.Next ()) != TR_NULL_PIN)

    return status;
} // StartTxSequence ()

bool StartRxAcqSequence ( const EV_Pgid& pgid, bool triggered , char *err_msg)
{
    bool status = true;
    int chnl = TR_NULL_PIN;

    unsigned32 data_SLNCHCTL[EV_HSIO_MAX_SD_NUM];
    memset (data_SLNCHCTL, 0, sizeof (data_SLNCHCTL));
    evHsioIterator Loop_2_rx (pgid, evHsioIterator::ev_hsio_chan_grp_2_rx);  // fmt002, one per RX P/N channel
    while ((chnl = Loop_2_rx.Next ()) != TR_NULL_PIN) {
        int hsio_normal_channel_index = HSIO_MAP_TO_NORMAL_CH (chnl);
        int hsio_sd_index = hsio_normal_channel_index / EV_HSIO_CHANNELS_PER_SD;
        int hsio_rx_channel_index_on_sd = ((hsio_normal_channel_index & ~0x3) % EV_HSIO_CHANNELS_PER_SD) / EV_HSIO_CHANNELS_PER_LANE;
	int data = (0x3 << ((hsio_rx_channel_index_on_sd * 2) + EVr_SERDES_SLNCHCTL_CHNL_SELECT_OFFSET + 16));
        data_SLNCHCTL[hsio_sd_index] |= data;
    } // while ((chnl = Loop_2_rx.Next ()) != TR_NULL_PIN)

    evHsioIterator Loop (pgid, evHsioIterator::ev_hsio_chan_grp_16_rx);  // fmt016, one write per HSIO Lapis
    while ((chnl = Loop.Next ()) != TR_NULL_PIN) {

        if (pollHsioForState (BPEST, chnl, EVr_BIBB_SD_BUSY, 0)) {
            TR_DEBUG0(EV_HSIO_LOAD_SEQUENCE, BIT_2, 0, "StartRxAcqSequence - SD is busy #1");
	    sprintf(err_msg, "Failed to start RX sequence. SDRam is busy for channel %d.", chnl);
            status = false;
        }

        // enable the RX channels which are active for current SD (based on active site)
        int hsio_normal_channel_index = HSIO_MAP_TO_NORMAL_CH (chnl);
        int hsio_sd_index = hsio_normal_channel_index / EV_HSIO_CHANNELS_PER_SD;
        evReg.Write(SLNCHCTL, chnl, data_SLNCHCTL[hsio_sd_index]);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "StartRxAcqSequence - Write (  SLNCHCTL, %5d, 0x%08x)", chnl, data_SLNCHCTL[hsio_sd_index]);

        // prime the SD SDRAM fifo (not needed but safe for bram use model)
	evReg.Write(SSDRCSR, chnl, EVr_SERDES_SDRAM_PRIME);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "StartRxAcqSequence - Write (  SLNCHCTL, %5d, 0x%08x)", chnl, EVr_SERDES_SDRAM_PRIME);
        if (pollHsioForState (BPEST, chnl, EVr_BIBB_SD_BUSY, 0)) {
            TR_DEBUG0(EV_HSIO_LOAD_SEQUENCE, BIT_2, 0, "StartRxAcqSequence - SD is busy #2");
	    sprintf(err_msg, "Failed to start RX sequence. SDRam is busy for channel %d.", chnl);
            status = false;
        }

        // If not triggered start, do the CPU start
        if(!triggered) {
            // start these pins NOW
	    evReg.Write(SLNCHCTL, chnl, EVr_SERDES_SLNCHCTL_RX_LAUNCH_CPU);
	    TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "StartRxAcqSequence - Write (  SLNCHCTL, %5d, 0x%08x)", chnl, EVr_SERDES_SLNCHCTL_RX_LAUNCH_CPU);
        } // if(!triggered)
	else {
            // start these pins on next triggered event
            evReg.Write(SLNCHCTL, chnl, EVr_SERDES_SLNCHCTL_RX_LAUNCH_TRIGGER);
	    TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "StartRxAcqSequence - Write (  SLNCHCTL, %5d, 0x%08x)", chnl, EVr_SERDES_SLNCHCTL_RX_LAUNCH_TRIGGER);
	} // else part of if(!triggered)

    } // while ((chnl = Loop.Next ()) != TR_NULL_PIN)

    return status;
} // StartRxAcqSequence ()

bool StopSequences ( const EV_Pgid& pgid , char *err_msg)
{
    bool status = true;
    int chnl = TR_NULL_PIN;

    evHsioIterator Loop (pgid, evHsioIterator::ev_hsio_chan_grp_16);  // fmt016, one write per HSIO Lapis
    while ((chnl = Loop.Next ()) != TR_NULL_PIN) {
        if (pollHsioForState (BPEST, chnl, EVr_BIBB_SD_BUSY, 0)) {
            TR_DEBUG0(EV_HSIO_LOAD_SEQUENCE, BIT_2, 0, "StopSequences - SD is busy");
	    sprintf(err_msg, "Failed to stop the sequence. SDRam is busy for channel %d.", chnl);
            status = false;
        } // if (pollHsioForState (BPEST, chnl, EVr_BIBB_SD_BUSY, 0))
        // stop these pins NOW
        evReg.Write(SLNCHCTL, chnl, EVr_SERDES_SLNCHCTL_TX_HALT_CPU | EVr_SERDES_SLNCHCTL_RX_HALT_CPU);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "StopSequences - Write (  SLNCHCTL, %5d, 0x%08x)", chnl, EVr_SERDES_SLNCHCTL_TX_HALT_CPU | EVr_SERDES_SLNCHCTL_RX_HALT_CPU);
    } // while ((chnl = Loop2.Next ()) != TR_NULL_PIN)
    // Now poll the SDONEST for both TX and RX channels
    chnl = TR_NULL_PIN;
    evHsioIterator Loop2 (pgid, evHsioIterator::ev_hsio_chan_grp_16);  // fmt016, one read per HSIO Lapis
    while ((chnl = Loop2.Next ()) != TR_NULL_PIN) {
        if (pollHsioForState (SDONEST, chnl, EVr_SDONEST_SD_TX_DONE | EVr_SDONEST_SD_RX_DONE, EVr_SDONEST_SD_TX_DONE | EVr_SDONEST_SD_RX_DONE)) {
            TR_DEBUG0(EV_HSIO_LOAD_SEQUENCE, BIT_2, 0, "StopSequences - TX/RX pin(s) failed to halt");
	    sprintf(err_msg, "Failed to stop the sequence. Channel %d failed to halt.", chnl);
            status = false;
        } // if (pollHsioForState (SDONEST, chnl, EVr_SDONEST_SD_DONE, EVr_SDONEST_SD_DONE))
    } // while ((chnl = Loop2.Next ()) != TR_NULL_PIN)

    return status;
} // StopSequences ()

// Set the match key data and mask.
void setMatchKeyData(const EV_Pgid& pgid, int numKeys,
                     const unsigned32 *KeyDataLower, const unsigned32 *KeyDataUpper,
                     const unsigned32 *KeyMaskLower, const unsigned32 *KeyMaskUpper)
{
    int chnl = TR_NULL_PIN;

    if ((numKeys < 1) || (numKeys > 4)) return;

    evHsioIterator Loop (pgid, evHsioIterator::ev_hsio_chan_grp_4_rx);  // fmt004, one write per rx chnl
    while ((chnl = Loop.Next ()) != TR_NULL_PIN) {

        if (TR_DEBUG (EV_HSIO_LOAD_SEQUENCE, BIT_28, FALSE)) {
            // set the match found control mode, 
            // to Stores status of first 32 match segments
            evReg.Write(SMCHFNDCTL, chnl, EVr_SMCHFNDCTL_SD_MCH_FND_MODE_WE | EVr_SMCHFNDCTL_SD_MCH_FND_MODE);
	    TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setMatchKeyData - Write (SMCHFNDCTL, %5d, 0x%08x)", chnl, EVr_SMCHFNDCTL_SD_MCH_FND_MODE_WE | EVr_SMCHFNDCTL_SD_MCH_FND_MODE);
        }
        else {
            // set the match found control mode, 
            // to Stores status of first 32 match segments that fail to find the match
            evReg.Write(SMCHFNDCTL, chnl, EVr_SMCHFNDCTL_SD_MCH_FND_MODE_WE);
	    TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setMatchKeyData - Write (SMCHFNDCTL, %5d, 0x%08x)", chnl, EVr_SMCHFNDCTL_SD_MCH_FND_MODE_WE);
        }
        // set the match key data
        evReg.Write(SMCHKEY0A, chnl, KeyDataLower[0]);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setMatchKeyData - Write ( SMCHKEY0A, %5d, 0x%08x)", chnl, KeyDataLower[0]);
        evReg.Write(SMCHKEY0B, chnl, KeyDataUpper[0]);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setMatchKeyData - Write ( SMCHKEY0B, %5d, 0x%08x)", chnl, KeyDataUpper[0]);
        evReg.Write(SMCHMSK0A, chnl, KeyMaskLower[0]);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setMatchKeyData - Write ( SMCHMSK0A, %5d, 0x%08x)", chnl, KeyMaskLower[0]);
        evReg.Write(SMCHMSK0B, chnl, KeyMaskUpper[0]);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setMatchKeyData - Write ( SMCHMSK0B, %5d, 0x%08x)", chnl, KeyMaskUpper[0]);
        if(numKeys == 1) continue;
        evReg.Write(SMCHKEY1A, chnl, KeyDataLower[1]);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setMatchKeyData - Write ( SMCHKEY1A, %5d, 0x%08x)", chnl, KeyDataLower[1]);
        evReg.Write(SMCHKEY1B, chnl, KeyDataUpper[1]);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setMatchKeyData - Write ( SMCHKEY1B, %5d, 0x%08x)", chnl, KeyDataUpper[1]);
        evReg.Write(SMCHMSK1A, chnl, KeyMaskLower[1]);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setMatchKeyData - Write ( SMCHMSK1A, %5d, 0x%08x)", chnl, KeyMaskLower[1]);
        evReg.Write(SMCHMSK1B, chnl, KeyMaskUpper[1]);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setMatchKeyData - Write ( SMCHMSK1B, %5d, 0x%08x)", chnl, KeyMaskUpper[1]);
        if(numKeys == 2) continue;
        evReg.Write(SMCHKEY2A, chnl, KeyDataLower[2]);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setMatchKeyData - Write ( SMCHKEY2A, %5d, 0x%08x)", chnl, KeyDataLower[2]);
        evReg.Write(SMCHKEY2B, chnl, KeyDataUpper[2]);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setMatchKeyData - Write ( SMCHKEY2B, %5d, 0x%08x)", chnl, KeyDataUpper[2]);
        evReg.Write(SMCHMSK2A, chnl, KeyMaskLower[2]);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setMatchKeyData - Write ( SMCHMSK2A, %5d, 0x%08x)", chnl, KeyMaskLower[2]);
        evReg.Write(SMCHMSK2B, chnl, KeyMaskUpper[2]);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setMatchKeyData - Write ( SMCHMSK2B, %5d, 0x%08x)", chnl, KeyMaskUpper[2]);
        if(numKeys == 3) continue;
        evReg.Write(SMCHKEY3A, chnl, KeyDataLower[3]);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setMatchKeyData - Write ( SMCHKEY3A, %5d, 0x%08x)", chnl, KeyDataLower[3]);
        evReg.Write(SMCHKEY3B, chnl, KeyDataUpper[3]);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setMatchKeyData - Write ( SMCHKEY3B, %5d, 0x%08x)", chnl, KeyDataUpper[3]);
        evReg.Write(SMCHMSK3A, chnl, KeyMaskLower[3]);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setMatchKeyData - Write ( SMCHMSK3A, %5d, 0x%08x)", chnl, KeyMaskLower[3]);
        evReg.Write(SMCHMSK3B, chnl, KeyMaskUpper[3]);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "setMatchKeyData - Write ( SMCHMSK3B, %5d, 0x%08x)", chnl, KeyMaskUpper[3]);

    }

} // setMatchKeyData ()

bool getRxLaunchStatus( const EV_Pgid& pgid )
{
    int chnl = TR_NULL_PIN;
    bool ready = true;  // defaults to true (ready)

    evHsioIterator Loop (pgid, evHsioIterator::ev_hsio_chan_grp_4_rx);  // fmt004, one write per rx chnl
    while ((ready == true) && ((chnl = Loop.Next ()) != TR_NULL_PIN)) {
        ready &= (EVr_SERDES_RX_READY_FOR_LAUNCH & evReg.Read(SRXLNCHST, chnl));
    } // while ((ready == true) && ...)

    return ready;

} // getRxLaunchStatus ()

bool getTxLaunchStatus( const EV_Pgid& pgid )
{
    int chnl = TR_NULL_PIN;
    bool ready = true;  // defaults to true (ready)

    evHsioIterator Loop (pgid, evHsioIterator::ev_hsio_chan_grp_16_tx);  // fmt016, one read per TX SD chnl
    while ((ready == true) && ((chnl = Loop.Next ()) != TR_NULL_PIN)) {
        ready &= (EVr_SERDES_TX_READY_FOR_LAUNCH & evReg.Read(STXLNCHST, chnl));
    } // while ((ready == true) && ...)

    return ready;

} // getTxLaunchStatus ()


void writeHsioReg( reg_names reg_name, int format, const EV_Pgid& pgid, int32 value, int site )
{
    TPAPinIterator pin_iter( pgid );
    int pin;
    evPin tPin;
    int32 tChan;
    int idx;
    bool channels[EV_NUM_HSIO_PINS]; // allocate the largest size based on the format use
    memset( channels, 0, sizeof(channels) );

    while ( ( pin = pin_iter.Next () ) != TR_NULL_PIN ) {
        tPin.Set(pin);
        if ( site > -1 ) {
            // site is specified, so operate only on the given site
            tChan = tPin.MapToTestCh(site);
            idx = (tChan - HSIOTX1P) / format;
            if( (idx >= 0 ) && (idx <= (EV_NUM_HSIO_PINS/format)) && (channels[idx] == false) ) {
                evReg.Write( reg_name, tChan, value );
		TR_DEBUG4 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "writeHsioReg - Write (0x%08x (%s), %5d, 0x%08x)", reg_name, (reg_name <= LAST_REG) ? reg_info[reg_name].name : "Unknown", tChan, value);
                channels[idx] =  true;
            } // if( (idx >= 0 ) && ...)
        } // if ( site > -1 )
        else {
            // site is NOT specified, so operate on ActiveSites
            ev_SiteIterator site_iter( cxt->ActiveSites );
            for( ev_SiteNumber site2 = site_iter.Start(); site_iter.Done() == FALSE; site2 = site_iter.Next() ) {
                tChan = tPin.MapToTestCh(site2);
                idx = (tChan - HSIOTX1P) / format;
                if( (idx >= 0 ) && (idx <= (EV_NUM_HSIO_PINS/format)) && (channels[idx] == false) ) {
                    evReg.Write( reg_name, tChan, value );
		    TR_DEBUG4 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "writeHsioReg - Write (0x%08x (%s), %5d, 0x%08x)", reg_name, (reg_name <= LAST_REG) ? reg_info[reg_name].name : "Unknown", tChan, value);
                    channels[idx] =  true;
                } // if( (idx >= 0 ) && ...)
            } // for( ev_SiteNumber site2 = site_iter.Start(); ...)
        } // else part of if ( site > -1 )
    } // while ( ( pin = pin_iter.Next () ) != TR_NULL_PIN )
} // writeHsioReg ()



//----------------------------------------------------------------
// Poll the hsio register until the state is achieved or timeout occurs.
//----------------------------------------------------------------
bool pollHsioForState (reg_names reg, int chnl, int mask, int state, double timeout) {

    TR_DEBUG6 (OINT, BIT_20, 0, "pollHsioForState (reg: 0x%08x (%s), chnl: %d, mask: 0x%08x, state: 0x%08x, timeout: %g)", reg, (reg <= LAST_REG) ? reg_info[reg].name : "Unknown", chnl, mask, state, timeout);
    // Poll the register until the state is achieved or timeout occurs.
    // The actual times vary for DCMs (about 1-2 us) and PLLs (1-30 ms).
    // Let's give it plenty of slack to avoid spurious errors.

    double endtime = ev_GetTime() + timeout;
    bool timed_out = true;

#if defined(PHASE_TPA_SIM)
    return false; // Saves the simulator from waiting for every poll to timeout!
#else

    while (timed_out && (ev_GetTime() < endtime)) {
        if ((evReg.Read(reg, chnl) & mask) == state) timed_out = false;
    }

    // If a thread swap occured during the system time call, the
    // timeout may be set incorrectly. Try once more for thread safety.
    if ((evReg.Read(reg, chnl) & mask) == state) timed_out = false;

    TR_DEBUG4 (OINT, BIT_20, 0, "pollHsioForState (reg: 0x%08x (%s), chnl: %d, ...) = %d", reg, (reg <= LAST_REG) ? reg_info[reg].name : "Unknown", chnl, timed_out);
    return timed_out;
#endif
}

bool doSetupTxJitterTable(int sd_idx, char *errMsg)
{
#define JITTER_MEM_TABLE_SIZE 512

    int chnl = sd_idx*EV_HSIO_CHANNELS_PER_SD + HSIOTX1P;
    if(pollHsioForState (SJITTERCSR, chnl, EVr_SJITTERCSR_SD_JITTER_BUSY, 0))
    {
        sprintf(errMsg, "Can not program jitter table, jitter is busy for channel %d", chnl);
	TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_25, 0, "evReg.Read(SJITTERCSR, chnl) = %08x", evReg.Read(SJITTERCSR, chnl));
	TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_25, 0, "Jitter Busy");
	return false;
    }

    // basic variables needed by this function
    ev_RTLS_serdes_jitter_type jitter_type = ev_conf.HSIO_Jitter_State.GetHSIOJitterType(sd_idx);
    float jitter_frequency = ev_conf.HSIO_Jitter_State.GetHSIOJitterFrequency(sd_idx);
    float jitter_period = 1.0/jitter_frequency;
    float user_period = ev_conf.HSIO_Jitter_State.GetHSIOJitterUI(sd_idx);
    int subrate = ev_conf.HSIO_Jitter_State.GetHSIOJitterSubRate(sd_idx);
    float hsUI = user_period/subrate;
    
    // trying to figure out jitter amplitude in steps
    int user_jitter_amplitude = ev_conf.HSIO_Jitter_State.GetHSIOJitterAmplitude(sd_idx);
    int jitter_amplitude_in_steps = (int)(user_jitter_amplitude*user_period*0.32/hsUI + 0.5); // round it

    float hsUI32 = hsUI*32.0;
    float max_jitter_period = JITTER_MEM_TABLE_SIZE*16*hsUI32;
    int steps_in_one_waveform =  (int)(jitter_period/hsUI32 + 0.5); // round it
    TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_25, 0, "jitter_period = %e, hsUI32 = %5e", jitter_period, hsUI32);
    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_25, 0, "initial steps_in_one_waveform = %5d", steps_in_one_waveform);

    if(steps_in_one_waveform == 0) {
	sprintf(errMsg, "Jitter frequency %e is too high. The highest jitter frequency supported is %e.", jitter_frequency, 1.0/hsUI32);
	return false;
    }
    else if(steps_in_one_waveform == 1) { // special high speed mode
	if(jitter_amplitude_in_steps > 1) {
	    int max_jitter_amplitude = (int)(hsUI/(user_period*0.32) + 0.5);
	    if(jitter_amplitude_in_steps > JITTER_MEM_TABLE_SIZE*4)
	    {
		sprintf(errMsg, "Jitter amplitude %d is too big for jitter frequency %e.\n\tThe biggest jitter amplitude that can be realized at this frequency is %d.\n\tThe biggest jitter amplitude that can be realized at slowest frequency %e is %d",
			user_jitter_amplitude, jitter_frequency, max_jitter_amplitude, 1.0/max_jitter_period, (int)(hsUI*JITTER_MEM_TABLE_SIZE/(user_period*0.08)));
	    }
	    else
	    {
		sprintf(errMsg, "Jitter amplitude %d is too big for jitter frequency %e.\n\tThe biggest jitter amplitude that can be realized at this frequency is %d.\n\tThe fastest jitter frequency at which this jitter amplitude can be realized is %e",
			user_jitter_amplitude, jitter_frequency, max_jitter_amplitude, 1.0/(40.96*user_jitter_amplitude*user_period));
	    }
	    return false;
	}
	// program the jitter HW
	evReg.Write(SJITTERCSR, chnl, 
		    EVr_SJITTERCSR_SD_JITTER_DN_PHASE_WE | EVr_SJITTERCSR_SD_JITTER_DN_PHASE
		    | EVr_SJITTERCSR_SD_JITTER_DEPTH_WE | 2 ); // 2 for 2 steps, see SD FPGA document
	evReg.Write(SJITTERIX, chnl, 0); // start from jitter table address 0
	evReg.Write(SJITTERDA, chnl, 0xF); // duration min is 2, so waveform is duplicated for two periods
	return true;
    }
    else if(steps_in_one_waveform == 2) { // repeat the waveform 8 times
	if(jitter_amplitude_in_steps > 1) {
	    int max_jitter_amplitude = (int)(hsUI/(user_period*0.32) + 0.5);
	    if(jitter_amplitude_in_steps > JITTER_MEM_TABLE_SIZE*4)
	    {
		sprintf(errMsg, "Jitter amplitude %d is too big for jitter frequency %e.\n\tThe biggest jitter amplitude that can be realized at this frequency is %d.\n\tThe biggest jitter amplitude that can be realized at slowest frequency %e is %d",
			user_jitter_amplitude, jitter_frequency, max_jitter_amplitude, 1.0/max_jitter_period, (int)(hsUI*JITTER_MEM_TABLE_SIZE/(user_period*0.08)));
	    }
	    else
	    {
		sprintf(errMsg, "Jitter amplitude %d is too big for jitter frequency %e.\n\tThe biggest jitter amplitude that can be realized at this frequency is %d.\n\tThe fastest jitter frequency at which this jitter amplitude can be realized is %e",
			user_jitter_amplitude, jitter_frequency, max_jitter_amplitude, 1.0/(40.96*user_jitter_amplitude*user_period));
	    }
	    return false;
	}
	// program the jitter HW
	evReg.Write(SJITTERCSR, chnl, 
		    EVr_SJITTERCSR_SD_JITTER_DN_PHASE_WE | EVr_SJITTERCSR_SD_JITTER_DEPTH_WE | 2 ); // 2 for 2 steps
	evReg.Write(SJITTERIX, chnl, 0); // start from jitter table address 0
	evReg.Write(SJITTERDA, chnl, 0x9); // one step up, followed by one step down
	return true;
    }
    else {
	// round the steps in waveform to multiples of 4
	steps_in_one_waveform = (steps_in_one_waveform + 2) >> 2; // round it
	steps_in_one_waveform <<= 2;
    }

    // every entry in jitter table has 16 steps in it
    int jitter_table_mem_size = ((steps_in_one_waveform - 1) / 16) + 1;

    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_25, 0, "user_period = %e", user_period);
    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_25, 0, "vertical step size = hsUI/32 = %e",  hsUI/32.0);
    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_25, 0, "jitter amplitude in time = user_period*ev_conf.HSIO_Jitter_State.GetHSIOJitterAmplitude(sd_idx)*0.01 = %e",
	       user_period*user_jitter_amplitude*0.01);
    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_25, 0, "vertical number of steps = (jitter amplitude in time)/(vertical step size) = %5d", jitter_amplitude_in_steps);
    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_25, 0, "adjusted steps_in_one_waveform = %5d", steps_in_one_waveform);

    if(jitter_table_mem_size > JITTER_MEM_TABLE_SIZE) {
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_25, 0, "jitter frequency %5d is too slow when user_period = %5d", jitter_frequency, user_period);
	sprintf(errMsg, "Jitter frequency %e is too slow. The slowest jitter frequency that can be achieved is %e.", jitter_frequency, 1.0/max_jitter_period);
	return false;
    }

    if(jitter_amplitude_in_steps*4 > steps_in_one_waveform) {
        int max_jitter_amplitude = (int)(jitter_period/(user_period*40.96) + 0.5);
	if (max_jitter_amplitude < 1) max_jitter_amplitude = 1;
	if(jitter_amplitude_in_steps > JITTER_MEM_TABLE_SIZE*4)
	{
	    sprintf(errMsg, "Jitter amplitude %d is too big for jitter frequency %e.\n\tThe biggest jitter amplitude that can be realized at this frequency is %d.\n\tThe biggest jitter amplitude that can be realized at slowest frequency %e is %d",
		    user_jitter_amplitude, jitter_frequency, max_jitter_amplitude, 1.0/max_jitter_period, (int)(hsUI*JITTER_MEM_TABLE_SIZE/(user_period*0.08)));
	}
	else
	{
	    sprintf(errMsg, "Jitter amplitude %d is too big for jitter frequency %e.\n\tThe biggest jitter amplitude that can be realized at this frequency is %d.\n\tThe fastest jitter frequency at which this jitter amplitude can be realized is %e",
		    user_jitter_amplitude, jitter_frequency, max_jitter_amplitude, 1.0/(40.96*user_jitter_amplitude*user_period));
	}
	return false;
    }

    // populate jitter values for the first quarter of the waveform
    int curr_step = 0;
    double pi = 3.1415926536;
    double target_step = 0.0;
    int steps_in_quarter_waveform = steps_in_one_waveform/4;
    int steps_in_half_waveform = steps_in_one_waveform/2;
    int steps_in_three_quarter_waveform = steps_in_one_waveform*3/4;
    bool quarterJitterTable[2048]; // true mean up, false means no move
    for(int index = 0; index < steps_in_quarter_waveform; index++){
	switch(jitter_type) {
	case EV_SERDES_JITTER_SQUARE:
	    target_step = (double)jitter_amplitude_in_steps;
	    break;
	case EV_SERDES_JITTER_TRIANGLE:
	    target_step = 4*(double)jitter_amplitude_in_steps*(double)index/(double)steps_in_one_waveform;
	    break;
	default: // EV_SERDES_JITTER_SINE
	    target_step = (double)jitter_amplitude_in_steps *
		(sin(2.0 * pi * ((double)index / (double)steps_in_one_waveform)));
	}

	if (curr_step < target_step - 0.5){ //#up steps
	    quarterJitterTable[index] = true;
	    curr_step++;
	}
	else {
	    quarterJitterTable[index] = false;
	}
	TR_DEBUG3 (EV_HSIO_LOAD_SEQUENCE, BIT_25, 0, "index = %5d, curr_step = %5d, target_step = %e", index, curr_step, target_step);
    }

    curr_step = 0;
    evReg.Write(SJITTERCSR, chnl, 
		EVr_SJITTERCSR_SD_JITTER_DN_PHASE_WE | EVr_SJITTERCSR_SD_JITTER_DEPTH_WE | (steps_in_one_waveform - 1) );
    evReg.Write(SJITTERIX, chnl, 0); // start from jitter table address 0
    // populate the whole jitter table from the quarter waveform, this way we garantee symmetry
    for(int jitter_mem_addr = 0; jitter_mem_addr < jitter_table_mem_size; jitter_mem_addr++){
	signed int jitter_mem_data = 0x0L; //the 2-bit (per step) packed data (into 32 bit words) to be written to memory
	for(int jitter_mem_step = 0; jitter_mem_step < 16; jitter_mem_step++){
	    int index = ((jitter_mem_addr*16) + jitter_mem_step) % steps_in_one_waveform;
	    if(index > steps_in_one_waveform) break;
	    int this_step_data = 0;
	    if (index < (steps_in_quarter_waveform)){ // first quarter only goes up
		if(quarterJitterTable[index]) {
		    this_step_data = 0x1L;
		}
		else {
		    this_step_data = 0x0L;
		}
	    }
	    else if (index < (steps_in_half_waveform)){ // second quarter only goes down
		if(quarterJitterTable[steps_in_half_waveform - index - 1]) {
	            this_step_data = 0x2L;
		}
		else {
		    this_step_data = 0x0L;
		}
	    }
	    else if (index < (steps_in_three_quarter_waveform)){
		if(quarterJitterTable[index - steps_in_half_waveform]) { // third quarter only goes down
	            this_step_data = 0x2L;
		}
		else {
		    this_step_data = 0x0L;
		}
	    }
	    else { // forth quarter only goes up

		if(quarterJitterTable[steps_in_one_waveform - index - 1]) {
		    this_step_data = 0x1L;
		}
		else {
		    this_step_data = 0x0L;
		}
	    }
	    jitter_mem_data += (this_step_data << jitter_mem_step*2);

	    // these are for debug printing only
	    if(this_step_data == 0x1L) {// step up
		curr_step++;
	    }
	    if(this_step_data == 0x2L) { // step down
		curr_step--;
	    }
	    TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_25, 0, "index = %5d, curr_step = %5d", index, curr_step);
	}
	evReg.Write(SJITTERDA, chnl, jitter_mem_data);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_25, 0, "Jitter mem fill, addr: %5d, data = %x", jitter_mem_addr, jitter_mem_data);
    }
    return true;
}

//-----------------------------------------------------------------------------
// program jitter table content if it is not loaded yet, or it's loaded but UI or subRate has been changed since
//-----------------------------------------------------------------------------
bool setupTxJitterTableIfNotAlready ( const EV_Pgid& pgid, char *errMsg)
{
    int chnl = TR_NULL_PIN;
    bool status = true;

    evHsioIterator Loop (pgid, evHsioIterator::ev_hsio_chan_grp_16_tx);  // fmt016, one per TX SD chnl
    while (((chnl = Loop.Next ()) != TR_NULL_PIN)) {
        int sd_idx = (chnl - HSIOTX1P) / EV_HSIO_CHANNELS_PER_SD;

	double boardRefClkPeriod = evHsioTiming::GetHsioRefClkPeriod (sd_idx / 2);
	int32 board_lapis_m_n_subrate = evHsioTiming::GetHsioMNSubRateValue (sd_idx);
	int fbDiv  = (board_lapis_m_n_subrate >> 16) & 0xFF;
	int inDiv  = (board_lapis_m_n_subrate >>  8) & 0xFF;
	int subDiv = (board_lapis_m_n_subrate >>  0) & 0xFF;
	int subDivVal  = (1 << subDiv);
	double userPeriod = (boardRefClkPeriod * inDiv * subDivVal) / (2 * fbDiv);

        // do we need to load the jitter table?
        // Ideally, I'd like to add one more condition, i.e. check to see if any segment in the sequence has the jitter bit ON. We've
        // loaded that information into the HW at the end of a sequence definition. Is it worthwhile to go read the HW to get it?
	if (// too costly? (evReg.Read(SJITTERCSR, chnl) & EVr_SJITTERCSR_SD_JITTER_SOURCE_SEL) && // Jitter is started by runtime segment attribute (see STXSADA).
	    (ev_conf.HSIO_Jitter_State.GetHSIOJitterAmplitude(sd_idx) > 0) // user has asked for jitter
	    &&(!ev_conf.HSIO_Jitter_State.GetHSIOJitterLoaded(sd_idx) // and jitter table is not loaded
	       || (ev_conf.HSIO_Jitter_State.GetHSIOJitterUI(sd_idx) > userPeriod + 1.0e-12) // or user period has been changed since the last load
	       || (ev_conf.HSIO_Jitter_State.GetHSIOJitterUI(sd_idx) < userPeriod - 1.0e-12) 
	       || (ev_conf.HSIO_Jitter_State.GetHSIOJitterSubRate(sd_idx) != subDivVal)))
	{
	    ev_conf.HSIO_Jitter_State.SetHSIOJitterUI(sd_idx,userPeriod);
	    ev_conf.HSIO_Jitter_State.SetHSIOJitterSubRate(sd_idx,subDivVal);
	    ev_conf.HSIO_Jitter_State.SetHSIOJitterLoaded(sd_idx, false);

	    // if the jitter tabel has not been loaded yet. We'll need to reload it
	    if(doSetupTxJitterTable(sd_idx, errMsg))
	    {
	       ev_conf.HSIO_Jitter_State.SetHSIOJitterLoaded(sd_idx, true);
	    }
	    else
	    {   // something went wrong while setting up jitter table
		status = false;
	    }
	}

    } // while

    return status;
}
#endif   // #if define(TPA)

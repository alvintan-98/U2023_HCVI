//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Author: Ted Johns
// Module: EVe_SerdesWaveform.hxx
//
// History:
//    10/05/09  MED  Initial version
//    1/24/10   TNJ  Syntax updates

#ifndef EVE_SERDESWAVEFORM_HXX
#define EVE_SERDESWAVEFORM_HXX

#include <map>
#include <etic/EVe_Sites.hxx>



const int SECTION_SIZE = 8192; // send the data in 8K chunks
const int DATA_BUFFER_SIZE = 16384; // data buffer size to send data through 24K
  
enum HsioMemType
{
  HSIO_SDRAM,
  HSIO_BRAM
};
  
class EVe_SerdesWaveform : public EVe_BaseEtic {
public: 
    enum Action_Code
    {
        SEND,   // Handle a send waveform definition.
        CAPTURE   // Handle a capture waveform definition.
    };
    // Constructor
    EVe_SerdesWaveform( Action_Code act,
      const EV_Pgid& pin_def,
      unsigned int symbol_count,
      HsioMemType memory_type,
      int address,
      bool is_multi_array,
      const ev_MinorId& minor_id,
      const char *file, unsigned32 line);
    
    Action_Code GetActionCode() const;    
    
    virtual boolean ParamCheck() const;

private:
    Action_Code Action;
    EV_Pgid PinDef;
    //ev_multi_int32 *waveform;
    unsigned int symbolCount;
    ev_tpa_num TpaIds;           // all TPAs for pgid
    ev_multi_int32 TPAsPerSite;  // all TPAs for pgid by site
    HsioMemType memoryType;
    int loadAddr;
    bool isMultiArray;
    
    //volatile ev_multi_int32 DataBuffer[DATA_BUFFER_SIZE];  // FIFO for pattern data download
    volatile int32 DataBuffer[DATA_BUFFER_SIZE];  // FIFO for pattern data download
    volatile int  WriteDataIndex;                // FIFO write pointer for TC
    volatile int  ReadDataIndex;                 // FIFO read pointer for TPA
    volatile boolean abort_load;
        
#if TPA   
    void LoadPatternData();
 
#endif

    ETIC_DECLARATIONS(EVe_SerdesWaveform);
};


class EVe_SerdesWaveformDCV : public EVe_BaseEtic {
public: 
    enum Action_Code
    {
        SEND,   // Handle a send waveform definition.
        CAPTURE   // Handle a capture waveform definition.
    };
    // Constructor
    EVe_SerdesWaveformDCV( Action_Code act,
      const int tChan,
      const char *waveName,
      int32 *array,
      unsigned int symbol_count,
      boolean isBram,
      unsigned int load_addr,
      boolean isCmp,
      int rpt_cnt,
      const ev_MinorId& minor_id,
      const char *file, unsigned32 line);
    
    virtual boolean ParamCheck() const;

private:
    Action_Code Action;
    const int tChannel;
    const char* waveformName;
    int32 *waveform;
    unsigned int symbolCount;
    unsigned int startLoadAddr;
    boolean isBram;
    boolean isCompare;
    int rptCount;
    ev_tpa_num TpaIds;           // all TPAs for pgid
    ev_multi_int32 TPAsPerSite;  // all TPAs for pgid by site
    
    
    volatile int32 DataBuffer[DATA_BUFFER_SIZE];  // FIFO for pattern data download
    volatile int  WriteDataIndex;                // FIFO write pointer for TC
    volatile int  ReadDataIndex;                 // FIFO read pointer for TPA
    volatile boolean abort_load;
        
#if TPA   
    void LoadDCVPatternData();
   // void LoadTxBram();
#endif

    ETIC_DECLARATIONS(EVe_SerdesWaveformDCV);
};


class EVe_SerdesWaveformCopy : public EVe_BaseEtic {
public: 
   
    // Constructor
    EVe_SerdesWaveformCopy( const EV_Pgid& pin_def,
                            HsioMemType src_memory_type,
                            int src_addr, 
                            unsigned32 data_size,
                            HsioMemType dest_memory_type, 
                            int dest_addr, 
                            int rpt_cnt,
                            const ev_MinorId& minor_id,
                            const char *file, 
                            unsigned32 line);
    
    
    virtual boolean ParamCheck() const;

private:
    
    EV_Pgid pgId;
    HsioMemType srcMemType;
    int srcAddr; 
    unsigned32 dataSize;
    HsioMemType destMemType;
    int destAddr; 
    int repeatCnt;
   
    ev_tpa_num TpaIds;           // all TPAs for pgid
    ev_multi_int32 TPAsPerSite;  // all TPAs for pgid by site
              
#if TPA   
    //void LoadPatternData();
   // void LoadTxBram();
#endif

    ETIC_DECLARATIONS(EVe_SerdesWaveformCopy);
};




void copy_master_to_slave ( const EV_Pgid& pgid, 
                            HsioMemType src_memory_type, 
                            int src_addr, 
                            unsigned32 src_size,
                            HsioMemType dest_memory_type, 
                            int dest_addr, 
                            int rpt_cnt = 1,
                            const char *source_file = NULL,
                            unsigned32 line_num = 0,
                            boolean param_check = false );    
                            
#endif    // #ifndef EVE_SERDESWAVEFORM_HXX

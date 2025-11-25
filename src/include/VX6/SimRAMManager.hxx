//
// Copyright (C) LTX 2009
//               ALL RIGHTS RESERVED
//
// Author: Hayk Hovsepyan
// Module: SimRAMManager.hxx
// Created: Nov 23, 2009
// Description: RAMManager object for HSIO RAMs simulation
//

#ifndef SIM_RAM_MANAGER_HXX
#define SIM_RAM_MANAGER_HXX

#include <vector>
#include <map>
#include <hsio_consts.h>

#include "FX1/FX1_register_names.h"

//>>Simulator interface definitions
const int32 SIZE_INT32 = sizeof( int32 );
const int32 BIT_SIZE_INT32 = SIZE_INT32 * 8;
const int32 SIZE_1K = 1024;
const int32 HSIO_SIMBOL_SIZE_IN_BITS = 10;
const int32 HSIO_MAX_PIN_COUNT = HSIO_MAX_RESOURCE_PER_SYSTEM; // 256;

const int32 HSIO_MAX_MEMORY_BIT_SIZE = 245 * SIZE_1K * HSIO_SIMBOL_SIZE_IN_BITS;
const int32 HSIO_MIN_RAM_ENTRY_BIT_SIZE = 40;

//const int32 HSIO_COMPARE_OR_EXPECT_RAM_ENTRY_BIT_SIZE = 44;
//const int32 HSIO_COMPARE_OR_EXPECT_RAM_ENTRY_COUNT = 6144;
const int32 HSIO_BLOCK_RAM_ENTRY_COUNT = 6144;

//const int32 HSIO_ACQUIRE_RAM_ENTRY_BIT_SIZE = HSIO_MIN_RAM_ENTRY_BIT_SIZE;
//const int32 HSIO_ACQUIRE_RAM_ENTRY_COUNT = 64;
const int32 REG_INITIAL_VALUE = 0;
const unsigned32 MAX_INT_VALUE = 0xFFFFFFFF;

typedef enum
{
/*
1-pin specific(specific to a single differential P or N signal/pin)
1-channel specific(specific for both P and N pins of TX or RX)
1-lane specific(specific to both TX and a RX channels)
4-lane specific(FPGA specific)
8-lane specific(an HSIO board specific)
*/    
    NON_SPECIFIC = -1,
    PIN_SPECIFIC = 1,
    CHANNEL_SPECIFIC = 2,
    LANE_SPECIFIC = 4,
    FPGA_SPECIFIC = 16,
    BOARD_SPECIFIC = 32
}HSIO_REGISTER_FORMAT;

typedef enum
{
    FIRST_HSIO_RAM
    
    , TX_SEG_ORDER_HSIO_RAM = FIRST_HSIO_RAM
    
    , RX_SEG_ORDER_HSIO_RAM
    
    , TX_SEG_POINTER_HSIO_RAM
    
    , RX_SEG_POINTER_HSIO_RAM
    
    , TX_SEG_LENGTH_HSIO_RAM
    
    , RX_SEG_LENGTH_HSIO_RAM
    
    , TX_SEG_ATTRIB_HSIO_RAM
    
    , RX_SEG_ATTRIB_HSIO_RAM
        
    , TX_PATTERN_LOG_HSIO_RAM
    
    , RX_DLOG_HSIO_RAM
    
    , TX_HSIO_BRAM
    
    , RX_HSIO_BRAM
    
    , SD_HSIO_RAM
    
    , JITTER_HSIO_RAM
    
    , MATCH_FOUND_DATA_HSIO_RAM
    
    , EYE_MASK_FAIL_COUNT_DATA_HSIO_RAM 
    
    , TX_DATA_SOURCE_HSIO_RAM
    
    , NONE_HSIO_RAM_TYPE
            
}HSIO_RAM_TYPE;

       
//>>forward declarations
class EV_TableParams;
class EV_TableRegister;
class EV_RAMManager;
//<<


enum RAM_REG_TYPE
{
    RAM_REG_TYPE_DATA,
    RAM_REG_TYPE_AUTOINCR_DATA,
    RAM_REG_TYPE_IND
};

class EV_TableParams
{
public:
    friend class EV_TableRegister;
    
    EV_TableParams(
        HSIO_RAM_TYPE tableRegType
        , int32 format
        , int32 entryCount
    );  
    
    EV_TableParams( const EV_TableParams& params );     
    
    //assumed that addEntryField will be called in right/accending order of entry bits
    void addEntryField( 
        int32 regName
        , RAM_REG_TYPE regType
    );
    
    std::vector< int32 > getAllEntryFields()const;
    
    int32 getMaxInstanceCount()const;
    
    int32 getINT32MemorySpace()const;
               
private:    
    HSIO_RAM_TYPE m_tableRegType;
    int32 m_format;        
    int32 m_maxEntryCount; 
    int32 m_maxEntrySize;
    
    //name of index register
    int32 m_autoIncrReg;
    
    //the filed causing autoincrement, it is kept separately from m_entryFields
    int32 m_autoIncrRegField;
    
    //list of all entry fields, except autoincrement field
    std::vector< int32 > m_entryFields; 

  
};

class EV_TableRegister
{
public:
    friend class EV_RAMManager;
    
    EV_TableRegister(      
        const EV_TableParams& param,
        int32 instanceNum//number of instance
    );
    
    EV_TableRegister(      
        const EV_TableRegister& tblReg
    ); 
       
    //REVIEW  
    //prohibit manual delete; the object will be freed from RAMManager destructor 
    ~EV_TableRegister();      
    
    bool write(
        int32 regName,//entryFieldId,
        int32 offset,//this is pin/channel number
        int32 value
    );    
    
    bool read(
        int32 regName,//entryFieldId
        int32 offset,//this is pin/channel number
        int32& value
    )const;    
          
private:    
    
    int32 getEntryFieldOffset( int32 regName )const;
    
    int32* getMemoryPtr(
        int32 regName//entryFieldId,
        , int32 offset//this is pin/channel number
        , int32& indexValue  
    )const;
    
    inline int32 getInstanceOffest( int32 offset )const;
    
    void incrementRamIndex( 
            int32 regName
            , int32 offset
            , int32 indexValue      
        )const;   
 
    const EV_TableParams m_params;    
    int32 m_instanceNum;       
    int32* m_pMemory;
};


//singleton object
class EV_RAMManager
{
public:
    
    
    static EV_RAMManager& getRAMManager();
    
    bool write(
        int32 regName, 
        int32 regOffset, 
        int32 value
    );
        
    bool read(
        int32 regName, 
        int32 regOffset, 
        int32& value
    )const;
        
private:        
    EV_RAMManager(); 
    ~EV_RAMManager();    
    
    void addTableRegisterList( 
        HSIO_RAM_TYPE ramName, 
        const std::vector< EV_TableRegister* >& tableRegList 
    );
        
    inline EV_TableRegister* getTableRegister( 
        int32 regName, 
        int32 instanceOffset 
    )const;
        
    friend class EV_TableParams;
    inline void addIndexRegParams( 
        int32 regName
        , unsigned32 maxValue 
    );
     
    //map of RAM registers type to their table registers
    std::vector< std::vector< EV_TableRegister* > > m_RamTableRegisters;
    
    //map of register names to their RAMs
    HSIO_RAM_TYPE m_regNameToRamType[ LAST_REG ];
        
    friend class EV_TableRegister;
    
    struct
    {
        unsigned32 m_maxValue;
        bool m_isOverflow;
    } m_indexRegToParams[ LAST_REG ];
        
    static EV_RAMManager m_instance;
};
//<<Simulator interface definition

extern "C" int32 write_sim( int32 reg_name, int32 reg_off, int32 data );
extern "C" int32 read_sim( int32 reg_name, int32 reg_off );

#endif //SIM_RAM_MANAGER_HXX


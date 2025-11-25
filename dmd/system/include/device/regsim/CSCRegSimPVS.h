#ifndef _REG_SIM_PVS_H_
#define _REG_SIM_PVS_H_

#include "CSCRegSimManager.h"
#include "system/include/device/regsim/CSCRegSimActPropMgr.h"
#include "system/include/common/CSCBasicTypes.h"
#include "system/include/device/regsim/CSCRegSimLocalBus.h"
#include "system/include/device/regsim/CSCRegDump.h"
#include "system/include/device/regsim/CSCRegSimDPIN96Memory.h"
#include "system/include/device/regsim/CSCRegSimPVS.h"

/**********************************************************************/
class PVSState
{
public: 
    typedef enum
    {
        PVS_SO_PVS,
        PVS_PVB_COUNT,
        PVS_PVB,
        PVS_EO_PVS,
        PVS_CRC32
    }PVS_STATE;

    PVSState();

    void reset();

    void setNext();

    PVS_STATE get() const;

    friend std::ostream& operator<<( std::ostream& out,const PVSState& obj );

private:
    PVS_STATE m_state;
};

class PVBState
{
public:
    typedef enum
    {
        PVB_SO_PVB,
        PVB_INST2,
        PVB_INST1,
        PVB_A1,
        PVB_A2,
        PVB_B1,
        PVB_B2,
        PVB_C1,
        PVB_C2,
        PVB_EO_PVB
    }PVB_STATE;

    PVBState();

    void reset();

    void setNext();

    PVB_STATE get() const;

    void set( PVB_STATE state );

    friend std::ostream& operator<<( std::ostream& out, const PVBState& obj );

private:
    PVB_STATE m_state;
};

class RegSimPVSVector
{
public:
    RegSimPVSVector( IN csc::UINT32 vectorCount );

    ~RegSimPVSVector();
    
    void reset();

    //TODO: the function should accumulate only 7 words per ChipId and commit LoadVector index change only if valid PVS
    bool addData( 
        IN csc::UINT32 data 
    );
    
    //The pointer will point to VECTOR_DATA_COUNT buffer of UINT32 words
    bool getVector( 
        OUT csc::UINT32*& pVectorData
    );

    bool isComplete();

private:
    typedef enum
    {
        VDT_Instr1,
        VDT_Instr2,
        VDT_Instr3,
        VDT_A1,
        VDT_A2,
        VDT_B1,
        VDT_B2,
        VDT_C1,
        VDT_C2,
    }VectorDataType;    

    static csc::UINT32 VECTOR_DATA_COUNT; // = 7
    static csc::UINT32 VECTOR_DATA_BIT_LEN; // = VECTOR_DATA_COUNT * UINT32_SIZE * 8
    static csc::UINT32 PVS_BLOCK_DATA_LEN;// = 2 * VECTOR_DATA_COUNT * 1024 B; which is 56 KB; are used to allocate memory
    

    static csc::UINT32 PVS_SIG_COUNT_LSB; // = 8
    static csc::UINT32 PVS_SIG_COUNT_BIT_SIZE; // = 12

    static csc::UINT32 PVB_INSTR3_LSB; // = 16
    static csc::UINT32 PVB_INSTR3_BIT_SIZE; // = 16

    bool getVDTParams( 
        IN VectorDataType vdt,
        OUT csc::UINT32& bitMSBOffset,
        OUT csc::UINT32& dataBitLen
    );
    
    static csc::UINT32 PVB_INSTR1_VECTOR_LSB; // = 0
    static csc::UINT32 PVB_INSTR1_VECTOR_BIT_SIZE; // = 32

    static csc::UINT32 PVB_INSTR2_VECTOR_LSB; // = 32
    static csc::UINT32 PVB_INSTR2_VECTOR_BIT_SIZE; // = 32

    static csc::UINT32 PVB_INSTR3_VECTOR_LSB; // = 64
    static csc::UINT32 PVB_INSTR3_VECTOR_BIT_SIZE; // = 16

    static csc::UINT32 PVB_A1_VECTOR_LSB; // = 80
    static csc::UINT32 PVB_A1_VECTOR_BIT_SIZE; // = 32

    static csc::UINT32 PVB_A2_VECTOR_LSB; // = 112
    static csc::UINT32 PVB_A2_VECTOR_BIT_SIZE; // = 16

    static csc::UINT32 PVB_B1_VECTOR_LSB; // = 128
    static csc::UINT32 PVB_B1_VECTOR_BIT_SIZE; // = 32

    static csc::UINT32 PVB_B2_VECTOR_LSB; // = 160
    static csc::UINT32 PVB_B2_VECTOR_BIT_SIZE; // = 16

    static csc::UINT32 PVB_C1_VECTOR_LSB; // = 176
    static csc::UINT32 PVB_C1_VECTOR_BIT_SIZE; // = 32

    static csc::UINT32 PVB_C2_VECTOR_LSB; // = 208
    static csc::UINT32 PVB_C2_VECTOR_BIT_SIZE; // = 16

    bool addVectorData(
        IN VectorDataType vdt,
        IN csc::UINT32 msbData
    );
    void getLeftAlignedMSBData( 
        IN OUT csc::UINT32& msbWordData, 
        IN csc::UINT32 lsbOfset, 
        IN csc::UINT32 dataBitCount 
    );

    
    csc::UINT32 m_maxPVBCount;
    BulkMemory32BitWord* m_pMemory;
    PVSState m_state;
    PVBState m_PVBState;
    csc::UINT32 m_PVSSignalCount;    
    csc::UINT32 m_PVBCount;
    csc::UINT32 m_currPVBCount;
    csc::UINT32 m_currGetPVBIndex;
    csc::UINT32 m_PVBSignalWordCount;
};
/**********************************************************************/
#endif //_REG_SIM_PVS_H_

#ifndef _REG_SIM_DPIN96_MEMORY_H_
#define _REG_SIM_DPIN96_MEMORY_H_

#include "CSCRegSimManager.h"

class RegSimPVSVector;

const csc::UINT32 VECTOR_WORD_COUNT = 14;
const csc::UINT32 VECTOR_WORD_COUNT_PER_CHIP_ID = VECTOR_WORD_COUNT / 2;
const csc::UINT32 DRAM_ROW_BYTE_SIZE = VECTOR_WORD_COUNT * UINT32_SIZE;
const csc::UINT32 TOTAL_DRAM_MEMORIES_BYTE_SIZE =  5 * 1024 * 1024 * DRAM_ROW_BYTE_SIZE;//280 MB memory space for all DPIN96 boards
/*>>
    const csc::UINT32 DRAM_ROW_MAX_COUNT = 0x2000000; //32MegaRows, corresponds to DPIN96-32M

    DRAM memory size with DRAM_ROW_MAX_COUNT = 0x2000000 and VECTOR_WORD_COUNT = 14 will be:
    DRAM memory size = DRAM_ROW_MAX_COUNT * VECTOR_WORD_COUNT * UINT32_SIZE = 0x70000000 = 1 879 048 192 Byte = 1.8 GB

    5 in TOTAL_DRAM_MEMORIES_BYTE_SIZE expression makes scale of actual memory size equal to 9(9 times smaller; 1.8 GB / 280 MB = 9 )
<<*/
class DRAMMemory : protected BulkMemory32BitWord
{
public:
    DRAMMemory( csc::UINT32 rowCount );

    bool write(
        IN ChipId chipId,
        IN csc::UINT32 vectorIndex,
        IN const csc::UINT32* pVectorData
    );

    bool getVectorDataPtr( //make virtual
        IN ChipId chipId,
        IN csc::UINT32 vectorIndex,
        OUT csc::UINT32*& pData
    );

private:
    csc::UINT32 m_rowCount;
    csc::UINT32 m_wordCount;
};

class RegSimDRAM : public DRAMMemory
{
public:
    RegSimDRAM( csc::UINT16 boardId, csc::UINT32 rowCount );
    ~RegSimDRAM();

    bool getPVSVector(
        IN ChipId chipId,
        OUT RegSimPVSVector*& pPVSVector
    );

    void dump(
        IN ChipId chipId,
        IN csc::UINT32 vectorIndex,
        IN csc::UINT32 vectorCount,
        std::ostream& outStream
    );

private:
    void getVectorLoadPointer( ChipId chipId );

    std::map< ChipId, RegSimPVSVector* > m_chipIdToPVSVector;
    csc::UINT16 m_boardId;
};

class RegSimDRAMs
{
public:
    static RegSimDRAMs& getInstance();

	void addDRAM(
		unsigned short module,
		unsigned short slot
	);

    bool getBoardPVSVector(
        IN csc::UINT16 boardId,
        IN ChipId chipId,
        OUT RegSimPVSVector*& pPVSVector
    );

    bool getDRAM(
        IN csc::UINT16 boardId,
        OUT RegSimDRAM*& pDRAM
    ) const;
	
private:
    RegSimDRAMs();
    ~RegSimDRAMs();

    std::map< csc::UINT16, RegSimDRAM* > m_boardDRAMMap;
};

#endif //_REG_SIM_DPIN96_MEMORY_H_

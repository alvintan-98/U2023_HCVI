#include <map>
#ifdef DEBUG
    #include "dmd_addr_impl.h"
#endif
#include "CSCRegSimManager.h"

using namespace std;
/************************************************************/
//DRAMMemory()>>>
DRAMMemory::DRAMMemory(
    csc::UINT32 rowCount
)
    :BulkMemory32BitWord( rowCount * VECTOR_WORD_COUNT ),
    m_rowCount( rowCount ),
    m_wordCount( rowCount * VECTOR_WORD_COUNT )
{
}

bool DRAMMemory::write(
    IN ChipId chipId,
    IN csc::UINT32 rowIndex,
    IN const csc::UINT32* pData
)
{
    if( rowIndex >= m_rowCount )
    {
        return false;
    }

    bool status;
    if( ChipId_BrodCast == chipId )
    {
        status = status || !write(
                                ChipId_IC0,
                                rowIndex,
                                pData
                            );

        status = status || !write(
                                ChipId_IC1,
                                rowIndex,
                                pData
                            );

        status = ( !status );
    }
    else
    {
        csc::UINT32 addr;

        addr = rowIndex * VECTOR_WORD_COUNT;
        if( ChipId_IC1 == chipId )
        {
            addr += VECTOR_WORD_COUNT / 2;
        }

        status = BulkMemory32BitWord::write( addr, pData, VECTOR_WORD_COUNT / 2 );
    }

    return status;
}

bool DRAMMemory::getVectorDataPtr(
    IN ChipId chipId,
    IN csc::UINT32 vectorIndex,
    OUT csc::UINT32*& pData
)
{
    if( vectorIndex >= m_rowCount )
    {
        return false;
    }

    csc::UINT32 dataOffset;

    dataOffset = vectorIndex * VECTOR_WORD_COUNT;
    if( ChipId_IC1 == chipId )
    {
        dataOffset += VECTOR_WORD_COUNT / 2;
    }

    pData = getDataPtr( dataOffset );
    return true;
}

//<<<DRAMMemory()
/************************************************************/
//RegSimDRAM()>>>
RegSimDRAM::RegSimDRAM( csc::UINT16 boardId, csc::UINT32 rowCount )
    :DRAMMemory( rowCount ),
    m_boardId( boardId )
{
    m_chipIdToPVSVector[ ChipId_IC0 ] = new RegSimPVSVector( rowCount );
    m_chipIdToPVSVector[ ChipId_IC1 ] = new RegSimPVSVector( rowCount );
}

RegSimDRAM::~RegSimDRAM()
{
  typedef std::map<ChipId, RegSimPVSVector *> PVSVectorMap;
  for (PVSVectorMap::iterator itr(m_chipIdToPVSVector.begin()), iEnd(m_chipIdToPVSVector.end()); itr != iEnd; ++itr)
    delete itr->second;
  m_chipIdToPVSVector.clear();
}

bool RegSimDRAM::getPVSVector(
    IN ChipId chipId,
    OUT RegSimPVSVector*& pPVSVector
)
{
    try
    {
        pPVSVector = m_chipIdToPVSVector.find( chipId )->second;
        return true;
    }
    catch( ... )
    {
    }

    return false;
}

void RegSimDRAM::dump(
    IN ChipId chipId,
    IN csc::UINT32 startVectorIndex,
    IN csc::UINT32 vectorCount,
    std::ostream& outStream
)
{
    //>>output header
    outStream << "Address" << setfill(' ') << setw(4) << " "
        << "Word6" << setfill(' ') << setw(4) << " "
        << "Word5" << setfill(' ') << setw(4) << " "
        << "Word4" << setfill(' ') << setw(4) << " "
        << "Word3" << setfill(' ') << setw(4) << " "
        << "Word2" << setfill(' ') << setw(4) << " "
        << "Word1" << setfill(' ') << setw(4) << " "
        << "Word0" << setfill(' ') << setw(4) << " "
        << endl;
    //<<

    //>>output DRAM table
    csc::UINT32* pVectorData = 0;
    csc::UINT32 endVectorIndex = startVectorIndex + vectorCount;

    for(    unsigned int i = startVectorIndex;
            i < endVectorIndex;
            ++i
    )
    {
        //>>output vector index
        if( false == getVectorDataPtr(
                            chipId,
                            i,
                            pVectorData
                        )
        )
        {
            break;
        }

        outStream << "0x" << uppercase << setfill('0') << setw(8)<< hex << i << dec << " ";
        //<<output vector index

        //>>output DRAM words: the output will be from 6 to 0 wordss
        for(    csc::UINT32 j = 0;
                j < VECTOR_WORD_COUNT_PER_CHIP_ID;
                ++j
        )
        {
            outStream << uppercase << setfill('0') << setw(8)<< hex << *(pVectorData + j) << dec << " ";
        }
        //<<output DRAM words from 6 to 0

        outStream << endl;
    }
    //<<output DRAM table
}
//<<<RegSimDRAM()
/************************************************************/
//RegSimDRAMs()>>>

RegSimDRAMs::RegSimDRAMs()
{
}

RegSimDRAMs::~RegSimDRAMs()
{
  typedef std::map<csc::UINT16, RegSimDRAM *> BoardDRAMMap;
  for (BoardDRAMMap::iterator itr(m_boardDRAMMap.begin()), iEnd(m_boardDRAMMap.end()); itr != iEnd; ++itr)
    delete itr->second;
  m_boardDRAMMap.clear();
}

RegSimDRAMs& RegSimDRAMs::getInstance()
{
	static RegSimDRAMs *instance = new RegSimDRAMs;

	return *instance;
}

void RegSimDRAMs::addDRAM(
	unsigned short module,
	unsigned short slot
)
{
	csc::UINT16 boardId;

	if( false == RegSimManager::getBoardID( (csc::UINT16)module, (csc::UINT16)slot, boardId ) )
	{
		return;
	}

    m_boardDRAMMap[ boardId ] = new RegSimDRAM( boardId, 128 * 1024 );//move to a global space
}

bool RegSimDRAMs::getBoardPVSVector(
    IN csc::UINT16 boardId,
    IN ChipId chipId,
    OUT RegSimPVSVector*& pPVSVector
)
{
    try
    {
        m_boardDRAMMap.find( boardId )->second->getPVSVector( chipId, pPVSVector );
        return true;
    }
    catch( ... )
    {
    }

    return false;
}

bool RegSimDRAMs::getDRAM(
    IN csc::UINT16 boardId,
    OUT RegSimDRAM*& pDRAM
) const
{
    try
    {
        pDRAM = m_boardDRAMMap.find( boardId )->second;
        return true;
    }
    catch( ... )
    {
    }

    return false;
}

//<<<RegSimDRAMs()
/************************************************************/

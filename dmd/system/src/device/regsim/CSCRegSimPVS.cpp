#ifdef DEBUG
    #include "dmd_addr_impl.h"
#endif
#include "CSCRegSimManager.h"

using namespace std;
/**********************************************************************/
//>>PVSState
PVSState::PVSState()
    :m_state( PVS_SO_PVS )
{
}

void PVSState::reset()
{
    m_state = PVS_SO_PVS;
}

void PVSState::setNext()
{
    if( PVS_CRC32 == m_state )
    {
        reset();
    }
    else
    {
        m_state = (PVS_STATE)(m_state + 1);
    }
}

PVSState::PVS_STATE PVSState::get() 
const 
{
    return m_state; 
}
//<<PVSState

/**********************************************************************/
//>>PVBState
PVBState::PVBState()
    :m_state( PVB_SO_PVB )
{
}

void PVBState::reset()
{
    m_state = PVB_SO_PVB;
}

void PVBState::setNext()
{
    if( PVB_EO_PVB == m_state )
    {
        reset();
    }
    else
    {
        m_state = (PVB_STATE)(m_state + 1);
    }
}

PVBState::PVB_STATE PVBState::get() 
const 
{ 
    return m_state; 
}

void PVBState::set( PVB_STATE state )
{ 
    m_state = state; 
}
//<<PVBState

/**********************************************************************/
//>>RegSimPVSVector
csc::UINT32 RegSimPVSVector::VECTOR_DATA_COUNT = 7;
csc::UINT32 RegSimPVSVector::VECTOR_DATA_BIT_LEN = VECTOR_DATA_COUNT * UINT32_SIZE * 8;
csc::UINT32 RegSimPVSVector::PVS_BLOCK_DATA_LEN = 2 * VECTOR_DATA_COUNT * 1024;// B; which is 56 KB; are used to allocate memory

csc::UINT32 RegSimPVSVector::PVS_SIG_COUNT_LSB = 8;
csc::UINT32 RegSimPVSVector::PVS_SIG_COUNT_BIT_SIZE = 12;

csc::UINT32 RegSimPVSVector::PVB_INSTR3_LSB = 16;
csc::UINT32 RegSimPVSVector::PVB_INSTR3_BIT_SIZE = 16;

csc::UINT32 RegSimPVSVector::PVB_INSTR1_VECTOR_LSB = 0;
csc::UINT32 RegSimPVSVector::PVB_INSTR1_VECTOR_BIT_SIZE = 32;

csc::UINT32 RegSimPVSVector::PVB_INSTR2_VECTOR_LSB = 32;
csc::UINT32 RegSimPVSVector::PVB_INSTR2_VECTOR_BIT_SIZE = 32;

csc::UINT32 RegSimPVSVector::PVB_INSTR3_VECTOR_LSB = 64;
csc::UINT32 RegSimPVSVector::PVB_INSTR3_VECTOR_BIT_SIZE = 16;

csc::UINT32 RegSimPVSVector::PVB_A1_VECTOR_LSB = 80;
csc::UINT32 RegSimPVSVector::PVB_A1_VECTOR_BIT_SIZE = 32;

csc::UINT32 RegSimPVSVector::PVB_A2_VECTOR_LSB = 112;
csc::UINT32 RegSimPVSVector::PVB_A2_VECTOR_BIT_SIZE = 16;

csc::UINT32 RegSimPVSVector::PVB_B1_VECTOR_LSB = 128;
csc::UINT32 RegSimPVSVector::PVB_B1_VECTOR_BIT_SIZE = 32;

csc::UINT32 RegSimPVSVector::PVB_B2_VECTOR_LSB = 160;
csc::UINT32 RegSimPVSVector::PVB_B2_VECTOR_BIT_SIZE = 16;

csc::UINT32 RegSimPVSVector::PVB_C1_VECTOR_LSB = 176;
csc::UINT32 RegSimPVSVector::PVB_C1_VECTOR_BIT_SIZE = 32;

csc::UINT32 RegSimPVSVector::PVB_C2_VECTOR_LSB = 208;
csc::UINT32 RegSimPVSVector::PVB_C2_VECTOR_BIT_SIZE = 16;

RegSimPVSVector::RegSimPVSVector( IN csc::UINT32 maxVectorCount )
    :m_maxPVBCount( maxVectorCount ),
    m_pMemory( new BulkMemory32BitWord( m_maxPVBCount * VECTOR_DATA_COUNT ) ),
    m_PVBCount( 0 ),
    m_currPVBCount( 0 ),
    m_currGetPVBIndex( 0 ),
    m_PVBSignalWordCount( 0 )
{
}

RegSimPVSVector::~RegSimPVSVector()
{
    delete m_pMemory;
}

void RegSimPVSVector::reset()
{
    m_state.reset();
    m_PVBState.reset();
    m_PVBCount = 0;
    m_currPVBCount = 0;
    m_currGetPVBIndex = 0;
    m_PVBSignalWordCount = 0;
}

bool RegSimPVSVector::addData( 
    IN csc::UINT32 data 
)
{
    std::cout << "RegSimPVSVector::addData()"                         
            << " data=0x" << std::hex<< data << std::dec
            << "\t m_PVSState=" << m_state
            << "\t m_PVBState=" << m_PVBState
            << "\t m_maxPVBCount=" << m_maxPVBCount
            << "\t m_PVBCount=" << m_PVBCount 
            << "\t m_currPVBCount=" << m_currPVBCount 
            << std::endl;

    switch( m_state.get() )
    {
    case PVSState::PVS_SO_PVS:
        
        //>>get sig_words
        m_PVSSignalCount = data;
        getLeftAlignedMSBData( 
            m_PVSSignalCount,    
            PVS_SIG_COUNT_LSB,
            PVS_SIG_COUNT_BIT_SIZE
        );
        //<<

        m_state.setNext();
        break;
    case PVSState::PVS_PVB_COUNT:
        
        //>>get PVB_count, starts from 0, 0 - means 1 PVB
        m_PVBCount = data;
        //<<

        //>>convert into normal count-value
        ++m_PVBCount;
        //<<

        if( m_PVBCount > m_maxPVBCount )
        {
            std::cout << "PVB count is greater then available vector number per board." << std::endl;
            throw "PVB count is greater then available vector number per board.";
        }

        m_state.setNext();
        break;
    case PVSState::PVS_PVB:
        switch( m_PVBState.get() )
        {
        case PVBState::PVB_SO_PVB:

            if( m_currPVBCount >= m_PVBCount )
            {
                std::cout << "Invalid PVB count is specified." << std::endl;
                throw "Invalid PVB count is specified.";
            }

            //>>get Instr3
            csc::UINT32 instr3Data;
            
            instr3Data = data;
            getLeftAlignedMSBData( 
                instr3Data,    
                PVB_INSTR3_LSB,
                PVB_INSTR3_BIT_SIZE                    
            );
            //<<

            //>>add Instr3 data to vector memory
            addVectorData(
                VDT_Instr3,
                instr3Data
            );
            //<<

            m_PVBState.setNext();
            break;
        case PVBState::PVB_INST2:
            
            //>>add data as Instr2 to vector memory
            addVectorData(
                VDT_Instr2,
                data
            );
            //<<

            m_PVBState.setNext();
            break;
        case PVBState::PVB_INST1:
            
            //>>add data as Instr1 to vector memory
            addVectorData(
                VDT_Instr1,
                data
            );
            //<<

            m_PVBState.setNext();
            break;
        case PVBState::PVB_A1:
            
            //>>add data as A1 to vector memory
            addVectorData(
                VDT_A1,
                data
            );
            //<<

            if( 0 == m_PVBSignalWordCount )//1 sig_words for each of A/B/C
            {
                m_PVBState.set( PVBState::PVB_B1 );
            }
            break;
        case PVBState::PVB_A2:

            //>>add data as A2 to vector memory
            addVectorData(
                VDT_A2,
                data
            );
            //<<

            m_PVBState.setNext();
            break;
        case PVBState::PVB_B1:

            //>>add data as B1 to vector memory
            addVectorData(
                VDT_B1,
                data
            );
            //<<

            if( 0 == m_PVBSignalWordCount )//1 sig_words for each of A/B/C
            {
                m_PVBState.set( PVBState::PVB_C1 );
            }
            break;
        case PVBState::PVB_B2:

            //>>add data as B2 to vector memory
            addVectorData(
                VDT_B2,
                data
            );
            //<<

            m_PVBState.setNext();
            break;
        case PVBState::PVB_C1:
            
            //>>add data as C1 to vector memory
            addVectorData(
                VDT_C1,
                data
            );
            //<<

            if( 0 == m_PVBSignalWordCount )//1 sig_words for each of A/B/C
            {
                m_PVBState.set( PVBState::PVB_EO_PVB );
            }
            break;
        case PVBState::PVB_C2:

            //>>add data as C2 to vector memory
            addVectorData(
                VDT_C2,
                data
            );
            //<<

            m_PVBState.setNext();
            break;
        case PVBState::PVB_EO_PVB:
            
            ++m_currPVBCount;
            m_PVBState.setNext();

            if( m_currPVBCount == m_PVBCount )
            {
                m_state.setNext();
            }

            break;
        default:
            //unknown case
            std::cout << "Unknown PVB_STATE" << std::endl;
            throw "Unknown PVB_STATE";
        }
        break;
    case PVSState::PVS_EO_PVS:
        m_state.setNext();
        break;
    case PVSState::PVS_CRC32:
        m_state.setNext();
        break;
    }

    return true;
}

bool RegSimPVSVector::getVector( 
    OUT csc::UINT32*& pVectorData
) 
{
    if( /*false == isComplete() Temporary commented-out
        ||*/ m_currGetPVBIndex >= m_currPVBCount )
    {
        return false;
    }

    pVectorData = m_pMemory->getDataPtr( m_currGetPVBIndex * VECTOR_DATA_COUNT );
    ++m_currGetPVBIndex;

    return true;
}

bool RegSimPVSVector::getVDTParams( 
    IN VectorDataType vdt,
    OUT csc::UINT32& bitMSBOffset,
    OUT csc::UINT32& dataBitLen
)
{
    csc::UINT32 lsbBitOffset;

    switch( vdt )
    {
    case VDT_Instr1:
        lsbBitOffset = PVB_INSTR1_VECTOR_LSB;
        dataBitLen = PVB_INSTR1_VECTOR_BIT_SIZE;
        break;
    case VDT_Instr2:
        lsbBitOffset = PVB_INSTR2_VECTOR_LSB;
        dataBitLen = PVB_INSTR2_VECTOR_BIT_SIZE;
        break;
    case VDT_Instr3:
        lsbBitOffset = PVB_INSTR3_VECTOR_LSB;
        dataBitLen = PVB_INSTR3_VECTOR_BIT_SIZE;
        break;
    case VDT_A1:
        lsbBitOffset = PVB_A1_VECTOR_LSB;
        dataBitLen = PVB_A1_VECTOR_BIT_SIZE;
        break;
    case VDT_A2:
        lsbBitOffset = PVB_A2_VECTOR_LSB;
        dataBitLen = PVB_A2_VECTOR_BIT_SIZE;
        break;
    case VDT_B1:
        lsbBitOffset = PVB_B1_VECTOR_LSB;
        dataBitLen = PVB_B1_VECTOR_BIT_SIZE;
        break;
    case VDT_B2:
        lsbBitOffset = PVB_B2_VECTOR_LSB;
        dataBitLen = PVB_B2_VECTOR_BIT_SIZE;
        break;
    case VDT_C1:
        lsbBitOffset = PVB_C1_VECTOR_LSB;
        dataBitLen = PVB_C1_VECTOR_BIT_SIZE;
        break;
    case VDT_C2:
        lsbBitOffset = PVB_C2_VECTOR_LSB;
        dataBitLen = PVB_C2_VECTOR_BIT_SIZE;
        break;
    default:
        return false;
    }

    bitMSBOffset = VECTOR_DATA_BIT_LEN - lsbBitOffset - dataBitLen;
    return true;
}

bool RegSimPVSVector::addVectorData(
    IN VectorDataType vdt,
    IN csc::UINT32 msbData
)
{
    //>>get VDT params
    bool isValid;
    csc::UINT32 msbBitOffset;
    csc::UINT32 dataBitLen;

    isValid = getVDTParams( 
                    vdt,
                    msbBitOffset,
                    dataBitLen
                );

    if( false == isValid )
    {
        return false;
    }
    //<<


    //>>get current vector memory buffer pointer
    csc::UINT32* pBuff;

    pBuff = m_pMemory->getDataPtr( m_currPVBCount * VECTOR_DATA_COUNT );
    //<<
/*Old algorithm
    //>>write data into buffer
    csc::UINT32 prefixBitCount;
    csc::UINT32 currDataBitPos;
    csc::BYTE* pData;
    csc::BYTE* pDest;

    
    pDest = (csc::BYTE*)pBuff + (msbBitOffset / 8);//dataBitLen
    pData = reinterpret_cast<csc::BYTE*> ( &msbData );
    prefixBitCount = msbBitOffset % 8;        

    for(    currDataBitPos = 0;
            currDataBitPos < dataBitLen;
            ++pDest, ++pData, currDataBitPos += 8
    )
    {
        (*pDest) |= ( (*pData) >> prefixBitCount );
        *(pDest + 1) |= ( (*pData) << ( 8 - prefixBitCount ) );
    }
    //<<write data into buffer
*/

    //>>write data into buffer
    csc::UINT32 prefixBitCount;
    csc::UINT32 currDataBitPos;
    csc::BYTE* pData;
    csc::BYTE* pDest;
    {
        csc::UINT32 t = 0x12345678;
        cout << " temp=0x" << hex << t << endl;
        csc::BYTE* p = reinterpret_cast<csc::BYTE*>(&t) + 3;
        cout << " temp address=0x" << (uintptr_t)&t << endl;//32_to_64_porting
        cout << " pByte + 3 =0x" << p << " *(pByte + 3) = 0x" << (csc::UINT32)(*(p)) << endl;
        cout << " pByte + 2 =0x" << (p-1) << " *(pByte + 2) = 0x" << (csc::UINT32)(*(p-1)) << endl;
        cout << " pByte + 1 =0x" << (p-2) << " *(pByte + 1) = 0x" << (csc::UINT32)(*(p-2)) << endl;
        cout << " pByte + 0 =0x" << (p-3) << " *(pByte + 0) = 0x" << (csc::UINT32)(*(p-3)) 
            << dec << endl;
    }


    pDest = (csc::BYTE*)pBuff + (msbBitOffset / 8) + dataBitLen/8 - 1;
    pData = reinterpret_cast<csc::BYTE*> ( &msbData );
    prefixBitCount = msbBitOffset % 8;        

    cout << " data=0x" << hex << msbData << dec
        << " msbBitOffset=" << msbBitOffset
        << " dataBitLen=" << dataBitLen
        << endl;

    cout << "pBuff:"
        << " word6-endAddr=0x" << hex << pBuff << dec
        << " word0-startAddr=0x" << hex << (uintptr_t)( ( reinterpret_cast<csc::BYTE*>(pBuff + 8) ) - 1) << dec
        << " prefixBitCount=" << prefixBitCount
        << endl;//32_to_64_porting

    for(    currDataBitPos = 0;
            currDataBitPos < dataBitLen;
            --pDest, ++pData, currDataBitPos += 8
    )
    {
        cout << "before change:"
            << " pDest=0x"<< hex << (uintptr_t)pDest << dec
            << " *pDest=0x"<< hex << (csc::UINT32)(*pDest) << dec
            << " pDest-1=0x"<< hex << (uintptr_t)(pDest -1) << dec
            << " *(pDest-1)=0x"<< hex << (csc::UINT32)(*(pDest - 1)) << dec
            << endl;//32_to_64_porting

        cout << " first part of data=0x" << (csc::UINT32)((*pData) << prefixBitCount)
             << " second part of data=0x" << (csc::UINT32)((*pData) << ( 8 - prefixBitCount ) )
             << endl;

        (*pDest) |= ( (*pData) << prefixBitCount );
        *(pDest - 1) |= ( (*pData) >> ( 8 - prefixBitCount ) );

        cout << "after change:"
            << " *pDest=0x"<< hex << (csc::UINT32)(*pDest) << dec
            << " *(pDest-1)=0x"<< hex << (csc::UINT32)(*(pDest - 1)) << dec
            << endl;
    }
    //<<write data into buffer

    return true;
}

void RegSimPVSVector::getLeftAlignedMSBData( 
    IN OUT csc::UINT32& msbWordData, 
    IN csc::UINT32 lsbOfset, 
    IN csc::UINT32 dataBitCount )
{
    //msbWordData = ( ( msbWordData >> lsbOfset ) << (UINT32_SIZE - dataBitCount) );
    msbWordData = ( msbWordData >> lsbOfset );
}

bool RegSimPVSVector::isComplete()
{
    return ( ( PVSState::PVS_SO_PVS == m_state.get() )
             && ( 0 != m_PVBCount )
             && ( m_PVBCount == m_currPVBCount )
            );
}
//<<RegSimPVSVector

//>>global operators
std::ostream& operator<<( std::ostream& out, const PVSState& obj )
{
    switch( obj.m_state )
    {
    case PVSState::PVS_SO_PVS:
        out << "PVS_SO_PVS";
        break;
    case PVSState::PVS_PVB_COUNT:
        out << "PVS_PVB_COUNT";
        break;
    case PVSState::PVS_PVB:
        out << "PVS_PVB";
        break;
    case PVSState::PVS_EO_PVS:
        out << "PVS_EO_PVS";
        break;
    case PVSState::PVS_CRC32:
        out << "PVS_CRC32";
        break;
    default:
        out << "PVS_UNKNOWN";
        break;
    }

    return out;
}

std::ostream& operator<<( std::ostream& out, const PVBState& obj )
{
    switch( obj.m_state )
    {
    case PVBState::PVB_SO_PVB:
        out << "PVB_SO_PVB";
        break;
    case PVBState::PVB_INST2:
        out << "PVB_INST2";
        break;
    case PVBState::PVB_INST1:
        out << "PVB_INST1";
        break;
    case PVBState::PVB_A1:
        out << "PVB_A1";
        break;
    case PVBState::PVB_A2:
        out << "PVB_A2";
        break;
    case PVBState::PVB_B1:
        out << "PVB_B1";
        break;
    case PVBState::PVB_B2:
        out << "PVB_B2";
        break;
    case PVBState::PVB_C1:
        out << "PVB_C1";
        break;
    case PVBState::PVB_C2:
        out << "PVB_C2";
        break;
    case PVBState::PVB_EO_PVB:
        out << "PVB_EO_PVB";
        break;
    default:
        out << "PVB_UNKNOWN";
        break;
    }

    return out;
}
//<<global operators

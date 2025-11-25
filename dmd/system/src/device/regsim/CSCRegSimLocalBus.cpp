#include "dmd_addr_impl.h"
#include "CSCRegSimManager.h"

#include <cstring>


#if 0 //unused code
//##This flavor of write should work for any instrument type.
void CSCRegSimManagerLocalBus::write(
    csc::UINT32 addr, 
    csc::UINT32 data
)
{
    m_offlineCache[ addr ] = data;
}

//##This flavor of read should work for any instrument type.
csc::UINT32 CSCRegSimManagerLocalBus::read(
    csc::UINT32 addr
)
{

    return( m_offlineCache[ addr ] );
}

//##This flavor of write is DPIN96-specific.
void CSCRegSimManagerLocalBus::write(
    csc::UINT32 page, 
    csc::UINT32 addr, 
    csc::UINT32 data
)
{
    //chipId value is stored in bits D0-1
    unsigned int chipId = (page & 0x03);
    //chipType value is stored in bits D2-4
    unsigned int chipType  = (page >> 2) & 0x07;

    switch( chipType ) 
    {
    case 3:
    case 4:
    case 5:
    case 6:
       // Assume that the caller really wants unpaged memory
       // (i.e. BI addr space).
       write( addr, data );
       return;
    default:
       break;
    }

    // ChipType loop
    for(    unsigned int i=0; 
            i<8; 
            ++i) 
    {   
        if ( ( i>2 ) && ( i<7 ) ) 
        {
            // this handles undefined chip types
            continue;
        }
        else if (chipType == 0x7) 
        {
            // broadcast to all chip types.
            // Omni
            page = (0<<2) | chipId;    
            write( page, addr, data );

            // IC
            page = (1<<2) | chipId;    
            write( page, addr, data );

            // MC
            page = (2<<2) | chipId;    
            write( page, addr, data );
        }
        else  
        {
            // ChipId loop
            for(    unsigned int j=0; 
                    j<3; 
                    ++j
            ) 
            {   
                if( ( i == chipType ) && ( j == chipId ) ) 
                {
                    /*>>Shift page info by 24 bits and OR it with 24-bit address; 
                    current max address is 0xD00400 which is smaller then 24 bit-length
                    <<*/
                    addr = GET_UNIQUE_REG_ADDRESS(page, addr);//( ( page & 0x1F ) << 24 ) | ( addr & 0xFFFFFF );
                    m_offlineCache[ addr ] = data;
                }
            }
            if( chipId == 0x3 )
            {
                // broadcast to all chips of this type.
                page = (chipType<<2) | 0;
                write( page, addr, data );

                page = (chipType<<2) | 1;
                write( page, addr, data );
            }
        }
    }
}

//##This flavor of read is DPIN96-specific.
csc::UINT32 CSCRegSimManagerLocalBus::read(
    csc::UINT32 page, 
    csc::UINT32 addr
)
{
    unsigned int chipType  = (page >> 2) & 0x07;
    unsigned int chipId    = (page & 0x03);
    csc::UINT32  readval;

    // The basic idea for broadcast read is to "OR" together the bits from
    // each register that is read.  The function should return a single value
    // to the caller.
    // Channel registers should also be read and "OR'ed" together according to
    // the Virtual pin map, but that's a little too complicated for now.

    switch (chipType) {
   case 3:
   case 4:
   case 5:
   case 6:
       // Assume that the caller really wants unpaged memory
       // (i.e. BI addr space).
       readval = read(addr);
       return(readval);
    }

    readval = 0;

    // ChipType loop
    for (unsigned int i=0; i<8; i++) 
    {   
        if ((i>2) && (i<7)) 
        {
            // this handles undefined chip types
            continue;
        }
        else if (chipType == 0x7) 
        {
            // broadcast to all chip types.
            // Omni
            page = (0<<2) | chipId;
            readval |= read(page, addr);
            // IC
            page = (1<<2) | chipId;    
            readval |= read(page, addr);
            // MC
            page = (2<<2) | chipId;    
            readval |= read(page, addr);
        }
        else  
        {
            // ChipId loop
            for (unsigned int j=0; j<3; j++) 
            {   
                if ((i == chipType) && (j == chipId)) 
                {
                    addr = GET_UNIQUE_REG_ADDRESS(page, addr);//( ( page & 0x1F ) << 24 ) | ( addr & 0xFFFFFF );
                    readval |= m_offlineCache[ addr ];
                }
            }
            if (chipId == 0x3) 
            {
                // broadcast to all chips of this type.
                page = (chipType<<2) | 0;
                readval |= read(page, addr);

                page = (chipType<<2) | 1;
                readval |= read(page, addr);
            }
        }
    }

    return(readval);
}
#endif //#if 0 //unused code
/*******************************************/

BulkMemory32BitWord::BulkMemory32BitWord( csc::UINT32 size )
    :m_size(size),
    m_buffer(0)        
{
    m_buffer = new csc::UINT32[ m_size ]();
}

BulkMemory32BitWord::~BulkMemory32BitWord()
{
    SKIP_DATAMAP_NOTUSED_WARNING;
    
    if( 0 != m_buffer )
    {
        delete[] m_buffer;
        m_buffer = 0;
    }
}

bool BulkMemory32BitWord::write(
    IN csc::UINT32 uniqueAddr, //IN 
    IN const csc::UINT32* pData, //IN 
    IN csc::UINT32 dataCount //IN 
)
{
    if( 0 == pData || uniqueAddr + dataCount >= m_size )
    {
#ifdef DEBUG        
    std::cout << "ASSERT: BulkMemory32BitWord::write():"
        << " uniqueAddr=0x" << std::hex << uniqueAddr << std::dec 
        << " dataCount=" << dataCount
        << " m_size=0x" << std::hex <<  m_size << std::dec
        << std::endl;
#endif        
        return false;
    }
    
    memcpy( (void*)&m_buffer[ uniqueAddr], (void*)pData, dataCount * UINT32_SIZE );
    return true;
}

bool BulkMemory32BitWord::read(
    IN csc::UINT32 uniqueAddr, //IN 
    OUT csc::UINT32* pData, //OUT
    IN csc::UINT32 dataCount //IN
)
{
    if( 0 == pData || uniqueAddr + dataCount >= m_size )
    {
#ifdef DEBUG        
    std::cout << "ASSERT: BulkMemory32BitWord::read()"
        << " uniqueAddr=0x" << std::hex << uniqueAddr << std::dec 
        << " dataCount=" << dataCount
        << " m_size=0x" << std::hex <<  m_size << std::dec
        << std::endl;
#endif        
    
        return false;
    }
            
    memcpy( (void*)pData, (void*)&m_buffer[ uniqueAddr], dataCount * UINT32_SIZE );
    return true;
}

csc::UINT32* BulkMemory32BitWord::getDataPtr( 
    IN csc::UINT32 dataOffset 
)const
{
    if( dataOffset >= m_size )
    {
        return 0;
    }
    
    return ( m_buffer + dataOffset );
}


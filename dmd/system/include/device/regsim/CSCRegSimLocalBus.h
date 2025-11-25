#ifndef _REG_SIM_MANAGER_LOCAL_BUS_H_
#define _REG_SIM_MANAGER_LOCAL_BUS_H_

#include <map>
#include "CSCBasicTypes.h"

#ifndef IN
    #define IN
#endif

#ifndef OUT
    #define OUT
#endif

#ifndef INOUT
    #define INOUT
#endif

class AssocciativeMemory
{
public:
private :
    typedef std::map<csc::UINT32, csc::UINT32> MemoryType;
    MemoryType m_memory;
};

class BulkMemory32BitWord
{
public:
    BulkMemory32BitWord( csc::UINT32 size );
    
    ~BulkMemory32BitWord();
    
    bool write(
        IN csc::UINT32 uniqueAddr, //IN 
        IN const csc::UINT32* pData, //IN 
        IN csc::UINT32 dataCount //IN 
    );

    bool read(
        IN csc::UINT32 uniqueAddr, //IN 
        OUT csc::UINT32* pData, //OUT
        IN csc::UINT32 dataCount //IN
    );

    csc::UINT32* getDataPtr( 
        IN csc::UINT32 dataOffset 
    )const;
    
private:
    //make private to disallow object copy
    BulkMemory32BitWord(BulkMemory32BitWord&){}
    
    csc::UINT32 m_size;
    csc::UINT32* m_buffer;
};
#endif //_REG_SIM_MANAGER_LOCAL_BUS_H_

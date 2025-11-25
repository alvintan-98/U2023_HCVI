#ifndef _REG_SIM_WRITE_ENABLE_BIT_H_
#define _REG_SIM_WRITE_ENABLE_BIT_H_
/**********************************************************************/
//>>WriteEnableBit data structure and functions

#include <vector>
class CSCWriteEnableBitMap; //forward declaration to prevent compilation error from CSCRegSimManager.h
#include "CSCRegSimManager.h"
#include "system/include/device/regsim/CSCRegSimActPropMgr.h"
#include "system/include/common/CSCBasicTypes.h"
#include "system/include/device/regsim/CSCRegSimLocalBus.h"
#include "system/include/device/regsim/CSCRegDump.h"
#include "system/include/device/regsim/CSCRegSimDPIN96Memory.h"
#include "system/include/device/regsim/CSCRegSimPVS.h"

typedef struct _WriteEnableBitData
{
    csc::UINT32 m_address;
    csc::UINT16 m_enableBitNumber;
    csc::UINT16 m_enabledBitStart;
    csc::UINT16 m_enabledBitEnd;
    csc::UINT16 m_enableBitValue;
    
    //Cross-ness is not implemented yet 
    csc::UINT32 m_crossAddress;//0 will indicate no cross-ness
    csc::UINT16 m_crossEnableBitNumber;
    csc::UINT16 m_crossEnableBitValue;
} WriteEnableBitData;

struct CSCWriteEnableBitData
{
    CSCWriteEnableBitData( 
        csc::BYTE section,
        csc::UINT32 address,
        csc::UINT16 enableBitNumber,
        csc::UINT16 enabledBitStart,
        csc::UINT16 enabledBitEnd, 
        csc::UINT16 enableBitValue
    );
       
    csc::UINT32 m_address;
    csc::UINT16 m_enableBitNumber;
    csc::UINT16 m_enabledBitStart;
    csc::UINT16 m_enabledBitEnd;
    csc::UINT16 m_enableBitValue;
    
    /*Nont used yet
    //Cross-ness is not implemented yet 
    csc::UINT32 m_crossAddress;//0 will indicate no cross-ness
    csc::UINT16 m_crossEnableBitNumber;
    csc::UINT16 m_crossEnableBitValue;
    */
};

class CSCWriteEnableBitMap
{
  public:
    CSCWriteEnableBitMap();    
    ~CSCWriteEnableBitMap();
    
    void setToNull(
        std::vector<CSCWriteEnableBitData*>::const_iterator& iter
    )const;

    bool findNext(
        IN csc::UINT32 address,
        OUT std::vector<CSCWriteEnableBitData*>::const_iterator& pWriteEnableBitData
    )const;
    
    static void removeWriteEnableBits(    
        IN const CSCWriteEnableBitData& writeEnableBitInfo,
        IN OUT csc::UINT32& data
    );

    friend std::ostream& operator<<( std::ostream& out, const CSCWriteEnableBitData& obj );

  private:
    std::vector<CSCWriteEnableBitData*> m_writeEnableBitsList;
};

extern WriteEnableBitData writeEnableBitMap[];

  /**
    Provides an information about the "write enable" bit as well as about the bits under control
    for the required register. The function required two parameters.
    The first is the address of the register, about which we want to get information.
    The second is the reference to the pointer to the found structure.
    The function returns TRUE if the information is found, and FALSE if not.
    Since there may be more than one row for the given register, user should take
    attention for the initialization of the second parameter.
    If the second parameter is zero, the function returns the first row.
    At the next call for the same register, the user should not change this second parameter.
    It will tell, that the call is not the first call and the user want to get next row.
    \par Synopsis bool findNextEnableBitData(UINT32 address, const WriteEnableBitData*& pWriteEnableBitData)
    \param[in] address: the address of the interested register
    \param[in] pWriteEnableBitData: the reference to the pointer, where the user are going to get the result;
    \           on firs call it is zero, on the next calls it contains the latest founded information
    \param[out] pWriteEnableBitData: the reference to the pointer to the founded information of the register;
    \           if there is no information, then the pointer is zero
    \par Example
    \code
    bool isNextBitData;
    const WriteEnableBitData * pRow = 0;
    while( findNextEnableBitData( 0x802000, pRow ))
    {
        printf("Register 0x802000: 0x%X, %d, %d, %d \n",
             (* pRow).m_address,
             (* pRow).m_enableBitNumber,
             (* pRow).m_enabledBitStart,
             (* pRow).m_enabledBitEnd);
        isNextBitData = true;
    }
    if (! isNextBitData)
    {
        printf("Register 0x802000: - no information\n");
    }
    \endcode
  */
std::ostream& operator<<( std::ostream& out,const WriteEnableBitData& obj );
//<<WriteEnableBit data structure and functions
/**********************************************************************/

#endif //_REG_SIM_WRITE_ENABLE_BIT_H_

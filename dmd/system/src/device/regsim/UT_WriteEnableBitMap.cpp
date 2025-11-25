#include "rt_common.h"
#include "dmd_addr.h"
#include "dmd_addr_impl.h"
#include "CSCRegSimManager.h"
#include "CSCWriteEnableBit.h"
#include <iostream>

using namespace std;
using namespace csc;

void findNextEnableBitDataTest(void);
void findNextEnableBitDataTest2(void);

void isValidToWriteTest(void);
void isValidToWriteTest2(void);

int findAllEBitRegisters(bool);

/////////////////////////////////////////////////////////////////////
int main()
{
    SKIP_DATAMAP_NOTUSED_WARNING;
    
    cout << "\nRegister simulator - UT_WriteEnableBitMap" << endl;
    printf("Hello UT_WriteEnableBitMap.\n\n");
    
    printf("Size of unsigned short = %d\n", sizeof(csc::UINT16));
    printf("Size of unsigned int = %d\n", sizeof(csc::UINT32));
    printf("Size of _WriteEnableBitData = %d\n", sizeof(WriteEnableBitData));
    printf("Number of eBit Objects in Map = %d\n", getSizeofWriteEnableBitMap());
    printf("Number of registers in Map = %d\n", findAllEBitRegisters(false));
    printf("\n");
   
    findNextEnableBitDataTest();
    findNextEnableBitDataTest2();
    isValidToWriteTest();
    isValidToWriteTest2();



//    printf("\n");
//    printf("Registers\n");
//    printf("---------\n");
//    int countOfReg = findAllEBitRegisters(true);
//    printf("\n");
    return 0;
}

// *******************************************
// *****                                 *****
// *****    findNextEnableBitDataTest    *****
// *****                                 *****
// *******************************************
void findNextEnableBitDataTest(void)
{

    csc::UINT32 regAddressLocalArray[] =
    {
       0x802066,
       0x802AAA,
       0x802000,
       0x802020,
       0x804080,
       0x804014,
       0x80A05C,
       0x802001,
       0x802002,
       0x802003,
       0x802000,
       0x802020,
       0x802066
   };

    bool isNextBitData;

    csc::UINT32 regAddressLocal;
    csc::UINT16 eBitNumLocal;
    csc::UINT16 eBitStartLocal;
    csc::UINT16 eBitEndLocal;

    const WriteEnableBitData * pRow = 0;

    for(int i=0; i < (int)(sizeof(regAddressLocalArray)/sizeof(csc::UINT32)); i++)
    {
        pRow = 0;
        isNextBitData = false;
        printf("\n");
        while( findNextEnableBitData( regAddressLocalArray[i], pRow ))
        {
            //regAddressLocal = (* pRow).m_address;
            //eBitNumLocal    = (* pRow).m_enableBitNumber;
            //eBitStartLocal  = (* pRow).m_enabledBitStart;
            //eBitEndLocal    = (* pRow).m_enabledBitEnd;
            
            // the same
            regAddressLocal = pRow->m_address;
            eBitNumLocal    = pRow->m_enableBitNumber;
            eBitStartLocal  = pRow->m_enabledBitStart;
            eBitEndLocal    = pRow->m_enabledBitEnd;
            printf("Register 0x%X: 0x%X, %u, %u, %u \n",
                 (unsigned int)regAddressLocalArray[i],
                 (unsigned int)regAddressLocal,
                 eBitNumLocal,
                 eBitStartLocal,
                 eBitEndLocal);
            isNextBitData = true;
        }
        if (! isNextBitData)
        {
            printf("Register 0x%X: - no information\n", (unsigned int)regAddressLocalArray[i]);
        }
    }
    printf("\n");
}

// *******************************************
// *****                                 *****
// *****    findNextEnableBitDataTest2    *****
// *****                                 *****
// *******************************************
void findNextEnableBitDataTest2(void)
{

    csc::UINT32 regAddressLocalArray[] =
    {
       RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x802066),
       RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x802AAA),
       RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x802000),
       RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x802020),
       RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x804080),
       RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x804014),
       RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x80A05C),
       RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x802001),
       RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x802002),
       RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x802003),
       RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x802000),
       RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x802020),
       RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x802066)
   };

    bool atLeastOneFound;
    bool isFound;

    csc::UINT32 regAddressLocal;
    csc::UINT16 eBitNumLocal;
    csc::UINT16 eBitStartLocal;
    csc::UINT16 eBitEndLocal;

    CSCWriteEnableBitMap nextBitMap;

    vector<CSCWriteEnableBitData*>::const_iterator pRow;

    for(int i=0; i < (int)(sizeof(regAddressLocalArray)/sizeof(csc::UINT32)); i++)
    {
        atLeastOneFound = false;
        isFound = true;
        printf("\n");

        nextBitMap.setToNull(pRow);
        while( isFound )
        {
            isFound = nextBitMap.findNext( regAddressLocalArray[i], pRow );
            if (isFound)
            {
                atLeastOneFound = true;

                //regAddressLocal = (* pRow).m_address;
                //eBitNumLocal    = (* pRow).m_enableBitNumber;
                //eBitStartLocal  = (* pRow).m_enabledBitStart;
                //eBitEndLocal    = (* pRow).m_enabledBitEnd;
            
                // the same
                
                regAddressLocal = (*pRow)->m_address;
                eBitNumLocal    = (*pRow)->m_enableBitNumber;
                eBitStartLocal  = (*pRow)->m_enabledBitStart;
                eBitEndLocal    = (*pRow)->m_enabledBitEnd;
                printf("Register 0x%X: 0x%X, %u, %u, %u \n",
                     (unsigned int)regAddressLocalArray[i],
                     (unsigned int)regAddressLocal,
                     eBitNumLocal,
                     eBitStartLocal,
                     eBitEndLocal);
            }
        }
        if (! atLeastOneFound)
        {
            printf("Register 0x%X: - no information\n", (unsigned int)regAddressLocalArray[i]);
        }
    }
    printf("\n");
}




// *******************************************
// *****                                 *****
// *****      isValidToWrite             *****
// *****                                 *****
// *******************************************
void isValidToWriteTest(void)
{
    typedef struct _IsVaildTestData
    {
        csc::UINT32 newData;
        csc::UINT32 oldData;
        csc::UINT32 regAddress;
    } IsVaildTestData;
    
    IsVaildTestData isVaildTestMap[] =
    {
        // newData, oldData, regAddress
/*
        {0x01110011, 0x00110091, 0x802000},
        {0x10000190, 0x11001100, 0x802020},
        {0x10000110, 0x11001100, 0x802020}
*/

        {0x00001000, 0x00000021, 0xC0035C},
        {0x00000800, 0x00000021, 0xC0035C},
        {0x00000A00, 0x00000021, 0xC0035C},
        {0x00000010, 0x00000021, 0xC0035C},
        {0x00000011, 0x00000021, 0xC0035C},
        {0x0000001F, 0x00000021, 0xC0035C},
        {0x00000100, 0x00000021, 0xC0035C},
        {0x00000101, 0x00000021, 0xC0035C},

        {0x00001000, 0x00000000, 0xC0035C},
        {0x00000800, 0x00000000, 0xC0035C},
        {0x00000A00, 0x00000000, 0xC0035C},
        {0x00000010, 0x00000000, 0xC0035C},
        {0x00000011, 0x00000000, 0xC0035C},
        {0x0000001F, 0x00000000, 0xC0035C},
        {0x00000100, 0x00000000, 0xC0035C},
        {0x00000101, 0x00000000, 0xC0035C},

        {0x000080C0, 0x00000000, 0x805FAC}, //   ok  / ok
        {0x000080C1, 0x00000000, 0x805FAC}, //   ok  / -No
        {0x0000003F, 0x00000000, 0x805FAC}, //   ok  / ok   
        {0x0000007F, 0x00000000, 0x805FAC}, //   -No / ok
        {0x000080C0, 0x00000000, 0x804F5C}, //   ok  / ok
        {0x000080C1, 0x00000000, 0x804F5C}, //   ok  / -No
        {0x0000003F, 0x00000000, 0x804F5C}, //   ok  / ok
        {0x0000007F, 0x00000000, 0x804F5C}, //   -No / ok


    };

    // Variables from writeEnableBitMap data 
    csc::UINT32 regAddressLocal;
    csc::UINT16 eBitNumLocal;
    csc::UINT16 eBitStartLocal;
    csc::UINT16 eBitEndLocal;

    // Variables for call
    csc::UINT32 newDataItem;
    csc::UINT32 oldDataItem;
    //csc::UINT32 regAddressItem;
    
    const WriteEnableBitData * pRow = 0;
    bool isValidToWriteFlag = false;

printf("\n\n*****      isValidToWrite             *****\n\n");

    
    for(int i=0; i < (int)(sizeof(isVaildTestMap)/sizeof(IsVaildTestData)); i++)
    {
        newDataItem                = isVaildTestMap[i].newData;
        oldDataItem                = isVaildTestMap[i].oldData;
        csc::UINT32 regAddressItem = isVaildTestMap[i].regAddress;   
        
        pRow = 0;
        int j=0;

        while( findNextEnableBitData( regAddressItem, pRow ))
        {
            j++;
            if (j>10) break;
            regAddressLocal = pRow->m_address;
            eBitNumLocal    = pRow->m_enableBitNumber;
            eBitStartLocal  = pRow->m_enabledBitStart;
            eBitEndLocal    = pRow->m_enabledBitEnd;

            printf("Register 0x%6X: 0x%6X, %2u, %2u, %2u.  Test: ",
                 (unsigned int)regAddressItem,
                 (unsigned int)regAddressLocal,
                 eBitNumLocal,
                 eBitStartLocal,
                 eBitEndLocal);

            printf("new data: 0x%8X, old data: 0x%8X, is valid to write: ",
                        (unsigned int)newDataItem,
                        (unsigned int)oldDataItem);

            isValidToWriteFlag = isValidToWrite_web(newDataItem, oldDataItem, * pRow);
            
            if (isValidToWriteFlag)
            {
                printf("OK\n");
            }
            else
            {
                printf("-----NO\n");
            }
        }
        //printf("j= %d\n", j);
        printf("\n");
        
        if (j>10)
        {
            printf("Local error, j= %d\n", j);
        }
    }
}

// *******************************************
// *****                                 *****
// *****      isValidToWrite2             *****
// *****                                 *****
// *******************************************
void isValidToWriteTest2(void)
{
    typedef struct _IsVaildTestData
    {
        csc::UINT32 newData;
        csc::UINT32 oldData;
        csc::UINT32 regAddress;
    } IsVaildTestData;
    
    IsVaildTestData isVaildTestMap[] =
    {
        // newData, oldData, regAddress
/*
        {0x01110011, 0x00110091, 0x802000},
        {0x10000190, 0x11001100, 0x802020},
        {0x10000110, 0x11001100, 0x802020}
*/

        {0x00001000, 0x00000021, RegSimManager::GetUniqueRegAddress( (csc::BYTE)IC, 0xC0035C )},
        {0x00000800, 0x00000021, RegSimManager::GetUniqueRegAddress( (csc::BYTE)IC, 0xC0035C )},
        {0x00000A00, 0x00000021, RegSimManager::GetUniqueRegAddress( (csc::BYTE)IC, 0xC0035C )},
        {0x00000010, 0x00000021, RegSimManager::GetUniqueRegAddress( (csc::BYTE)IC, 0xC0035C )},
        {0x00000011, 0x00000021, RegSimManager::GetUniqueRegAddress( (csc::BYTE)IC, 0xC0035C )},
        {0x0000001F, 0x00000021, RegSimManager::GetUniqueRegAddress( (csc::BYTE)IC, 0xC0035C )},
        {0x00000100, 0x00000021, RegSimManager::GetUniqueRegAddress( (csc::BYTE)IC, 0xC0035C )},
        {0x00000101, 0x00000021, RegSimManager::GetUniqueRegAddress( (csc::BYTE)IC, 0xC0035C )},

        {0x00001000, 0x00000000, RegSimManager::GetUniqueRegAddress( (csc::BYTE)IC, 0xC0035C )},
        {0x00000800, 0x00000000, RegSimManager::GetUniqueRegAddress( (csc::BYTE)IC, 0xC0035C )},
        {0x00000A00, 0x00000000, RegSimManager::GetUniqueRegAddress( (csc::BYTE)IC, 0xC0035C )},
        {0x00000010, 0x00000000, RegSimManager::GetUniqueRegAddress( (csc::BYTE)IC, 0xC0035C )},
        {0x00000011, 0x00000000, RegSimManager::GetUniqueRegAddress( (csc::BYTE)IC, 0xC0035C )},
        {0x0000001F, 0x00000000, RegSimManager::GetUniqueRegAddress( (csc::BYTE)IC, 0xC0035C )},
        {0x00000100, 0x00000000, RegSimManager::GetUniqueRegAddress( (csc::BYTE)IC, 0xC0035C )},
        {0x00000101, 0x00000000, RegSimManager::GetUniqueRegAddress( (csc::BYTE)IC, 0xC0035C )},
                                                                              
        {0x000080C0, 0x00000000, RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x805FAC )}, //   ok  / ok
        {0x000080C1, 0x00000000, RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x805FAC )}, //   ok  / -No
        {0x0000003F, 0x00000000, RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x805FAC )}, //   ok  / ok   
        {0x0000007F, 0x00000000, RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x805FAC )}, //   -No / ok
        {0x000080C0, 0x00000000, RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x804F5C )}, //   ok  / ok
        {0x000080C1, 0x00000000, RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x804F5C )}, //   ok  / -No
        {0x0000003F, 0x00000000, RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x804F5C )}, //   ok  / ok
        {0x0000007F, 0x00000000, RegSimManager::GetUniqueRegAddress( (csc::BYTE)MCFPGA, 0x804F5C )}, //   -No / ok


    };

printf("\n\n*****      isValidToWrite2             *****\n\n");


    // Variables from writeEnableBitMap data 
    csc::UINT32 regAddressLocal;
    csc::UINT16 eBitNumLocal;
    csc::UINT16 eBitStartLocal;
    csc::UINT16 eBitEndLocal;

    // Variables for call
    csc::UINT32 newDataItem;
    csc::UINT32 oldDataItem;
    //csc::UINT32 regAddressItem;

    bool atLeastOneFound;
    bool isFound;


    CSCWriteEnableBitMap eBitMap;
    vector<CSCWriteEnableBitData*>::const_iterator pRow;

    bool isValidToWriteFlag = false;
    
    for(int i=0; i < (int)(sizeof(isVaildTestMap)/sizeof(IsVaildTestData)); i++)
    {

        newDataItem                = isVaildTestMap[i].newData;
        oldDataItem                = isVaildTestMap[i].oldData;
        csc::UINT32 regAddressItem = isVaildTestMap[i].regAddress;   
        
        int j=0;

        atLeastOneFound = false;
        isFound         = true;
        eBitMap.setToNull(pRow);
        while(isFound)
        {
            isFound = eBitMap.findNext( regAddressItem, pRow );
            if (isFound)
            {
                j++;
                if (j>10) break;
                regAddressLocal = (*pRow)->m_address;
                eBitNumLocal    = (*pRow)->m_enableBitNumber;
                eBitStartLocal  = (*pRow)->m_enabledBitStart;
                eBitEndLocal    = (*pRow)->m_enabledBitEnd;

                printf("Register 0x%6X: 0x%6X, %2u, %2u, %2u.  Test: ",
                     (unsigned int)regAddressItem,
                     (unsigned int)regAddressLocal,
                     eBitNumLocal,
                     eBitStartLocal,
                     eBitEndLocal);

                printf("new data: 0x%8X, old data: 0x%8X, is valid to write: ",
                            (unsigned int)newDataItem,
                            (unsigned int)oldDataItem);

                isValidToWriteFlag = eBitMap.isValidToWrite(newDataItem, oldDataItem, **pRow);
                
                if (isValidToWriteFlag)
                {
                    printf("OK\n");
                }
                else
                {
                    printf("-----NO\n");
                }
            }
        }
        //printf("j= %d\n", j);
        printf("\n");
        if (j>10)
        {
            printf("Local error, j= %d\n", j);
        }
    }
}


// *******************************************
// *****                                 *****
// *****      findAllEBitRegisters       *****
// *****                                 *****
// *******************************************
int findAllEBitRegisters(bool verbose)
{
    //printf("\nHi findAllEBitRegisters\n");
    
    const WriteEnableBitData * pCurrentRow;
    const WriteEnableBitData * pLastRow;

    // Preparation for viewing of all array
    pCurrentRow = writeEnableBitMap;
    pLastRow = writeEnableBitMap + getSizeofWriteEnableBitMap();

    int countOfReg = 0;
    csc::UINT32 address = 0;
    while(pCurrentRow<pLastRow)
    {
        if ((*pCurrentRow).m_address != address)
        {
            address = (*pCurrentRow).m_address;
            countOfReg++;
            if (verbose)
            {
                printf("0x%6X\n", (unsigned int)address);
            }        
        }        
        ++pCurrentRow;
    }

    return countOfReg;
}


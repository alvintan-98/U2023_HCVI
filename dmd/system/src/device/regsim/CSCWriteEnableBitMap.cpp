#include "dmd_addr_impl.h"
#include "CSCRegSimManager.h"

using namespace std;

CSCWriteEnableBitData::CSCWriteEnableBitData( 
    csc::BYTE section,
    csc::UINT32 address,
    csc::UINT16 enableBitNumber,
    csc::UINT16 enabledBitStart,
    csc::UINT16 enabledBitEnd, 
    csc::UINT16 enableBitValue
)
    :m_address( RegSimManager::GetUniqueRegAddress( 
        (csc::BYTE)section, 
        RegSimManager::removeBIAddressShift(address) ) 
    ),
    m_enableBitNumber(enableBitNumber),
    m_enabledBitStart(enabledBitStart),
    m_enabledBitEnd(enabledBitEnd),
    m_enableBitValue(enableBitValue)
{
}

CSCWriteEnableBitMap::CSCWriteEnableBitMap()
{
    CSCWriteEnableBitData* pWreb;

    //IC
        //DCRNG
        //PE
    pWreb = new CSCWriteEnableBitData( IC, 0xD00400,  1,  0,  0,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xD00400,  1,  0,  0,  1},   //IC_PE_PMU_RNG_CTL
    pWreb = new CSCWriteEnableBitData( IC, 0xD00400,  3,  2,  2,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xD00400,  3,  2,  2,  1},   //  "-"
            //Central Registers
    pWreb = new CSCWriteEnableBitData( IC, 0xC001C0,  1,  0,  0,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC001C0,  1,  0,  0,  1},   //PE_CENT_MNTR
    pWreb = new CSCWriteEnableBitData( IC, 0xC001C0,  3,  2,  2,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC001C0,  3,  2,  2,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC001C4,  1,  0,  0,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC001C4,  1,  0,  0,  1},   //PE_CPU_FORCE
    pWreb = new CSCWriteEnableBitData( IC, 0xC001C4,  3,  2,  2,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC001C4,  3,  2,  2,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC001C4,  5,  4,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC001C4,  5,  4,  4,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC0035C,  4,  0,  3,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC0035C,  4,  0,  3,  1},   //PE_MID_DAC_CAL
    pWreb = new CSCWriteEnableBitData( IC, 0xC0035C,  8,  5,  7,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC0035C,  8,  5,  7,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC0035C, 11,  9, 10,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC0035C, 11,  9, 10,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC001C8,  2,  0,  1,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC001C8,  2,  0,  1,  1},   //PE_PLL
    pWreb = new CSCWriteEnableBitData( IC, 0xC001C8,  5,  3,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC001C8,  5,  3,  4,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC001C8,  8,  6,  7,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC001C8,  8,  6,  7,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC001C8, 10,  9,  9,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC001C8, 10,  9,  9,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00358,  6,  0,  5,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00358,  6,  0,  5,  1},   //PE_UPPER_DAC_CAL
    pWreb = new CSCWriteEnableBitData( IC, 0xC00358, 12,  7, 11,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00358, 12,  7, 11,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00358, 15, 13, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00358, 15, 13, 14,  1},   //  "-"
            //Comparator Register
    pWreb = new CSCWriteEnableBitData( IC, 0xC00144,  4,  0,  3,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00144,  4,  0,  3,  1},   //PE_COMP_A_DSK
    pWreb = new CSCWriteEnableBitData( IC, 0xC00144,  7,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00144,  7,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00144, 13,  8, 12,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00144, 13,  8, 12,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00144, 15, 14, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00144, 15, 14, 14,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00148,  5,  0,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00148,  5,  0,  4,  1},   //PE_COMP_A_FEAD
    pWreb = new CSCWriteEnableBitData( IC, 0xC00148,  8,  7,  7,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00148,  8,  7,  7,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC0014C,  4,  0,  3,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC0014C,  4,  0,  3,  1},   //PE_COMP_B_DSK
    pWreb = new CSCWriteEnableBitData( IC, 0xC0014C,  7,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC0014C,  7,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC0014C, 13,  8, 12,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC0014C, 13,  8, 12,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC0014C, 15, 14, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC0014C, 15, 14, 14,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00150,  5,  0,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00150,  5,  0,  4,  1},   //PE_COMP_B_FEAD
    pWreb = new CSCWriteEnableBitData( IC, 0xC00150,  8,  7,  7,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00150,  8,  7,  7,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00140,  2,  0,  1,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00140,  2,  0,  1,  1},   //PE_COMP_CFG
    pWreb = new CSCWriteEnableBitData( IC, 0xC00140,  5,  4,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00140,  5,  4,  4,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00140,  7,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00140,  7,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00140, 10,  8,  9,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00140, 10,  8,  9,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00140, 15, 14, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00140, 15, 14, 14,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00154,  6,  0,  5,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00154,  6,  0,  5,  1},   //PE_COMP_CFG
    pWreb = new CSCWriteEnableBitData( IC, 0xC00154,  8,  7,  7,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00154,  8,  7,  7,  1},   //  "-"
            //Driver Register
    pWreb = new CSCWriteEnableBitData( IC, 0xC0010C,  4,  0,  3,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC0010C,  4,  0,  3,  1},   //PE_D_DSK
    pWreb = new CSCWriteEnableBitData( IC, 0xC0010C,  7,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC0010C,  7,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC0010C, 13,  8, 12,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC0010C, 13,  8, 12,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC0010C, 15, 14, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC0010C, 15, 14, 14,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00110,  4,  0,  3,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00110,  4,  0,  3,  1},   //PE_D_FEAD
    pWreb = new CSCWriteEnableBitData( IC, 0xC00110,  7,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00110,  7,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00110, 13,  8, 12,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00110, 13,  8, 12,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00110, 15, 14, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00110, 15, 14, 14,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00104,  3,  0,  2,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00104,  3,  0,  2,  1},   //PE_DRV_CFG
    pWreb = new CSCWriteEnableBitData( IC, 0xC00104,  5,  4,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00104,  5,  4,  4,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00104,  7,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00104,  7,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00104, 11, 10, 10,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00104, 11, 10, 10,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00104, 15, 13, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00104, 15, 13, 14,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00108,  1,  0,  0,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00108,  1,  0,  0,  1},   //PE_DRV_CNTL
    pWreb = new CSCWriteEnableBitData( IC, 0xC00108,  3,  2,  2,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00108,  3,  2,  2,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00108,  5,  4,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00108,  5,  4,  4,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00108,  7,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00108,  7,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00108, 11, 10, 10,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00108, 11, 10, 10,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00108, 13, 12, 12,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00108, 13, 12, 12,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00108, 15, 14, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00108, 15, 14, 14,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00100,  2,  0,  1,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00100,  2,  0,  1,  1},   //PE_DRV_DIN_T
    pWreb = new CSCWriteEnableBitData( IC, 0xC00100,  5,  3,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00100,  5,  3,  4,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00100,  7,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00100,  7,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00100,  9,  8,  8,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00100,  9,  8,  8,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC0011C,  4,  0,  3,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC0011C,  4,  0,  3,  1},   //PE_DRV_DOUT_T
    pWreb = new CSCWriteEnableBitData( IC, 0xC0011C,  9,  5,  8,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC0011C,  9,  5,  8,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC0011C, 14, 10, 13,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC0011C, 14, 10, 13,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00114,  4,  0,  3,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00114,  4,  0,  3,  1},   //PE_EN_DSK
    pWreb = new CSCWriteEnableBitData( IC, 0xC00114,  7,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00114,  7,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00114, 13,  8,  8,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00114, 13,  8,  8,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00114, 15, 14, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00114, 15, 14, 14,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00118,  4,  0,  3,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00118,  4,  0,  3,  1},   //PE_EN_FEAD
    pWreb = new CSCWriteEnableBitData( IC, 0xC00118,  7,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00118,  7,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00118, 13,  8, 12,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00118, 13,  8, 12,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00118, 15, 14, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00118, 15, 14, 14,  1},   //  "-"
            //PPMU Register
    pWreb = new CSCWriteEnableBitData( IC, 0xC00180,  1,  0,  0,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00180,  1,  0,  0,  1},   //PE_PPMU_CFG
    pWreb = new CSCWriteEnableBitData( IC, 0xC00180,  3,  2,  2,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00180,  3,  2,  2,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00180,  5,  4,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00180,  5,  4,  4,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00180,  7,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00180,  7,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00180,  9,  8,  8,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00180,  9,  8,  8,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00180, 11, 10, 10,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00180, 11, 10, 10,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00180, 13, 12, 12,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00180, 13, 12, 12,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC0018C,  4,  0,  3,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC0018C,  4,  0,  3,  1},   //PE_PPMU_DIAG
    pWreb = new CSCWriteEnableBitData( IC, 0xC0018C,  7,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC0018C,  7,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00188,  1,  0,  0,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00188,  1,  0,  0,  1},   //PE_PPMU_EXT_F_S
    pWreb = new CSCWriteEnableBitData( IC, 0xC00188,  3,  2,  2,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00188,  3,  2,  2,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00188,  5,  4,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00188,  5,  4,  4,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00188,  7,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00188,  7,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00184,  8,  0,  7,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00184,  8,  0,  7,  1},   //PE_PPMU_IR
    pWreb = new CSCWriteEnableBitData( IC, 0xC00190,  2,  0,  1,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00190,  2,  0,  1,  1},   //PE_PPMU_VR
    pWreb = new CSCWriteEnableBitData( IC, 0xC00190,  5,  3,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00190,  5,  3,  4,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0xC00190,  8,  6,  7,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xC00190,  8,  6,  7,  1},   //  "-"
        //System                                                                                    
    pWreb = new CSCWriteEnableBitData( IC, 0x800208,  8,  0,  0,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800208,  8,  0,  0,  1},   //IC_BI_EVENT_IN_CTRL
    pWreb = new CSCWriteEnableBitData( IC, 0x800208,  9,  1,  1,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800208,  9,  1,  1,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x800208, 10,  2,  2,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800208, 10,  2,  2,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x800208, 11,  3,  3,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800208, 11,  3,  3,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x800208, 12,  4,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800208, 12,  4,  4,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x800208, 13,  5,  5,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800208, 13,  5,  5,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x800208, 14,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800208, 14,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x800208, 15,  7,  7,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800208, 15,  7,  7,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x80020C,  8,  0,  0,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x80020C,  8,  0,  0,  1},   //IC_BI_EVENT_OUT_CTRL
    pWreb = new CSCWriteEnableBitData( IC, 0x80020C,  9,  1,  1,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x80020C,  9,  1,  1,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x80020C, 10,  2,  2,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x80020C, 10,  2,  2,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x80020C, 11,  3,  3,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x80020C, 11,  3,  3,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x80020C, 12,  4,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x80020C, 12,  4,  4,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x80020C, 13,  5,  5,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x80020C, 13,  5,  5,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x80020C, 14,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x80020C, 14,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x80020C, 15,  7,  7,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x80020C, 15,  7,  7,  1},   //  "-"
    // to review                                                                                    
    pWreb = new CSCWriteEnableBitData( IC, 0x800500,  7,  0,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800500,  7,  0,  6,  1},   //IC_OMNI_URAM_INIT_CSR
    pWreb = new CSCWriteEnableBitData( IC, 0x800084,  7,  0,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800084,  7,  0,  4,  1},   //IC_SF_PIPE_DPTH
    pWreb = new CSCWriteEnableBitData( IC, 0x800084, 15,  8, 12,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800084, 15,  8, 12,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x800210,  7,  0,  3,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800210,  7,  0,  3,  1},   //IC_VMC0_EVENT_IO_CTRL
    pWreb = new CSCWriteEnableBitData( IC, 0x800210, 15,  8, 11,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800210, 15,  8, 11,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x800210, 23, 16, 19,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800210, 23, 16, 19,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x800210, 31, 24, 27,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800210, 31, 24, 27,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x800218,  7,  0,  3,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800218,  7,  0,  3,  1},   //IC_VMC1_EVENT_IO_CTRL
    pWreb = new CSCWriteEnableBitData( IC, 0x800218, 15,  8, 11,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800218, 15,  8, 11,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x800218, 23, 16, 19,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800218, 23, 16, 19,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x800218, 31, 24, 27,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x800218, 31, 24, 27,  1},   //  "-"
            //32Meg
    pWreb = new CSCWriteEnableBitData( IC, 0xA0007C, 15, 14, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xA0007C, 15, 14, 14,  1},   //IC_FIFO_STATUS
        //Top                                                                                       
    pWreb = new CSCWriteEnableBitData( IC, 0xA00000,  8,  0,  7,  1); m_writeEnableBitsList.push_back( pWreb ); //{0xA00000,  8,  0,  7,  1},   //IC_BUS_CFG
    //MCFPGA                                                                                        
        //VMC_CAPTURE                                                                               
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805200,  7,  0,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805200,  7,  0,  6,  1},   //VMC_CGEN_CSR
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805250,  7,  0,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805250,  7,  0,  6,  1},   //VMC_CGEN_DES0
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805250, 15,  8, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805250, 15,  8, 14,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805250, 19, 16, 18,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805250, 19, 16, 18,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805258,  7,  0,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805258,  7,  0,  6,  1},   //VMC_CGEN_DES1
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805258, 15,  8, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805258, 15,  8, 14,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805258, 19, 16, 18,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805258, 19, 16, 18,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805260,  7,  0,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805260,  7,  0,  6,  1},   //VMC_CGEN_DES2
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805260, 15,  8, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805260, 15,  8, 14,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805260, 19, 16, 18,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805260, 19, 16, 18,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805268,  7,  0,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805268,  7,  0,  6,  1},   //VMC_CGEN_DES3
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805268, 15,  8, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805268, 15,  8, 14,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805268, 19, 16, 18,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805268, 19, 16, 18,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805240,  5,  0,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805240,  5,  0,  4,  1},   //VMC_CGEN_DES_CSR
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805240,  7,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805240,  7,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805230,  7,  0,  2,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805230,  7,  0,  2,  1},   //VMC_CGEN_INPUT_FILTER_CSR
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805230, 15,  8, 11,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805230, 15,  8, 11,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805230, 23, 16, 21,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805230, 23, 16, 21,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805020,  7,  0,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805020,  7,  0,  6,  1},   //VMC_CLC_CSR
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805104,  7,  0,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805104,  7,  0,  6,  1},   //VMC_CSC_CSR
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805300, 15,  0, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805300, 15,  0, 14,  1},   //VMC_DCM_CSR
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805300, 19, 16, 18,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805300, 19, 16, 18,  1},   //  "-"
        //VMC_CMM                                                                                   
            //32Meg                                                                                 
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805FAC, 15,  6,  7,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805FAC, 15,  6,  7,  1},   //VMC_CMM_CSR - has zero
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805FAC, 15,  0,  5,  0); m_writeEnableBitsList.push_back( pWreb ); //{0x805FAC, 15,  0,  5,  0},   //  "-"
        //VMC_SCAN                                                                            
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x803100,  7,  0,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x803100,  7,  0,  6,  1},   //VMC_SCAN_CSR
        //VMC_SEQ                                                  
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x802000,  7,  0,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x802000,  7,  0,  6,  1},   //VMC_VGEN_CSR
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x802000, 12, 11, 11,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x802000, 12, 11, 11,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x802000, 14, 13, 13,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x802000, 14, 13, 13,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x802000, 22, 20, 21,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x802000, 22, 20, 21,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x802000, 27, 24, 26,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x802000, 27, 24, 26,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x802020,  7,  0,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x802020,  7,  0,  6,  1},   //VMC_VGEN_LOCAL_CTRLR
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x802020, 23, 16, 22,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x802020, 23, 16, 22,  1},   //  "-"
        //VMC_SYS                                                  
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805434,  3,  0,  2,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805434,  3,  0,  2,  1},   //VMC_RTE_IN_CSR0
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805434,  7,  4,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805434,  7,  4,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805434, 11,  8, 10,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805434, 11,  8, 10,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805434, 15, 12, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805434, 15, 12, 14,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805430,  7,  0,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805430,  7,  0,  6,  1},   //VMC_RTE_IO_CTRL
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805430, 15,  8, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805430, 15,  8, 14,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805430, 23, 16, 22,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805430, 23, 16, 22,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x805430, 31, 24, 30,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x805430, 31, 24, 30,  1},   //  "-"
        //VMC_VLOAD                                                
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x804080,  7,  0,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x804080,  7,  0,  6,  1},   //VMC_VLC_CSR
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x804014,  7,  0,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x804014,  7,  0,  6,  1},   //VMC_VLD_CSR
        //VMC_VMM                                                  
            //32Meg                                                
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x804F5C, 15,  6,  7,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x804F5C, 15,  6,  7,  1},   //VMC_VMM_CSR - has zero
    pWreb = new CSCWriteEnableBitData( MCFPGA, 0x804F5C, 15,  0,  5,  0); m_writeEnableBitsList.push_back( pWreb ); //{0x804F5C, 15,  0,  5,  0},   //  "-"
    //BI                                                                                            
        //System                                                                                    
    pWreb = new CSCWriteEnableBitData( BI, 0x0001E0,  7,  4,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0001E0,  7,  4,  6,  1},   //BI_JTAG_CSR
    pWreb = new CSCWriteEnableBitData( BI, 0x000048, 15,  0, 14,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x000048, 15,  0, 14,  1},   //BI_PWR_CTRL
    pWreb = new CSCWriteEnableBitData( BI, 0x000048, 31, 16, 30,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x000048, 31, 16, 30,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x000008, 13, 12, 12,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x000008, 13, 12, 12,  1},   //BI_RST
        //Trigger                                                                                   
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D4, 12,  0,  0,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D4, 12,  0,  0,  1},   //BI_BP_EVENT_CTRL
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D4, 13,  1,  1,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D4, 13,  1,  1,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D4, 14,  2,  2,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D4, 14,  2,  2,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D4, 15,  3,  3,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D4, 15,  3,  3,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D4, 16,  4,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D4, 16,  4,  4,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D4, 17,  5,  5,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D4, 17,  5,  5,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D4, 18,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D4, 18,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D4, 19,  7,  7,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D4, 19,  7,  7,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000DC, 12,  0,  0,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000DC, 12,  0,  0,  1},   //BI_BP_EVENT_LPBK
    pWreb = new CSCWriteEnableBitData( BI, 0x0000DC, 13,  1,  1,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000DC, 13,  1,  1,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000DC, 14,  2,  2,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000DC, 14,  2,  2,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000DC, 15,  3,  3,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000DC, 15,  3,  3,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000DC, 16,  4,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000DC, 16,  4,  4,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000DC, 17,  5,  5,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000DC, 17,  5,  5,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000DC, 18,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000DC, 18,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000DC, 19,  7,  7,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000DC, 19,  7,  7,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000CC,  7,  0,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000CC,  7,  0,  6,  1},   //BI_EVENT_CSR
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D0, 12,  0,  0,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D0, 12,  0,  0,  1},   //BI_IC_EVENT_CTRL
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D0, 13,  1,  1,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D0, 13,  1,  1,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D0, 14,  2,  2,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D0, 14,  2,  2,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D0, 15,  3,  3,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D0, 15,  3,  3,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D0, 16,  4,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D0, 16,  4,  4,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D0, 17,  5,  5,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D0, 17,  5,  5,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D0, 18,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D0, 18,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D0, 19,  7,  7,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D0, 19,  7,  7,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D8, 12,  0,  0,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D8, 12,  0,  0,  1},   //BI_IC_EVENT_LPBK
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D8, 13,  1,  1,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D8, 13,  1,  1,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D8, 14,  2,  2,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D8, 14,  2,  2,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D8, 15,  3,  3,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D8, 15,  3,  3,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D8, 16,  4,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D8, 16,  4,  4,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D8, 17,  5,  5,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D8, 17,  5,  5,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D8, 18,  6,  6,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D8, 18,  6,  6,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x0000D8, 19,  7,  7,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x0000D8, 19,  7,  7,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( BI, 0x000148,  5,  0,  4,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x000148,  5,  0,  4,  1},   //BI_TRG_BKPL
    pWreb = new CSCWriteEnableBitData( IC, 0x000148,  9,  8,  8,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x000148,  9,  8,  8,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x000148, 20, 16, 19,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x000148, 20, 16, 19,  1},   //  "-"
    pWreb = new CSCWriteEnableBitData( IC, 0x000148, 23, 24, 31,  1); m_writeEnableBitsList.push_back( pWreb ); //{0x000148, 23, 24, 31,  1},   //  "-" the bits under control are located to the left of the Write-Enable bit.
}

CSCWriteEnableBitMap::~CSCWriteEnableBitMap()
{
    //>>free write-enableBits map
    std::vector<CSCWriteEnableBitData*>::iterator iter;

    for(    iter = m_writeEnableBitsList.begin();
            iter != m_writeEnableBitsList.end();
            ++iter
    )
    {           
#ifdef DEBUG_ALLOC      
        cout << "CSCWriteEnableBitMap::~CSCWriteEnableBitMap(): Going to free "
            <<  (*iter)
            << endl;
#endif     
        delete (*iter);
    }
    
    m_writeEnableBitsList.clear();
    //<<
}

void CSCWriteEnableBitMap::setToNull(
    vector<CSCWriteEnableBitData*>::const_iterator& iter
)const
{
    iter = m_writeEnableBitsList.end();
}

bool CSCWriteEnableBitMap::findNext(
    IN csc::UINT32 address,
//    OUT const CSCWriteEnableBitData*& pWriteEnableBitData)
    OUT vector<CSCWriteEnableBitData*>::const_iterator& pWriteEnableBitData
)const
{
    bool isNextBitData = false;

    vector<CSCWriteEnableBitData*>::const_iterator pCurrentRow;

    // Checking, whether this call is not the first call for the given register
    if( m_writeEnableBitsList.end() == pWriteEnableBitData)
    {
        pCurrentRow = m_writeEnableBitsList.begin();     // writeEnableBitMap;
    }
    else
    {
        pCurrentRow = pWriteEnableBitData + 1;
    }

    vector<CSCWriteEnableBitData*>::const_iterator pLastRow;
    pLastRow = m_writeEnableBitsList.end();// + sizeof(m_writeEnableBitsList) / sizeof(CSCWriteEnableBitData);

    // Searching, started from the set position
    while(pCurrentRow != pLastRow)
    {
        if ((*pCurrentRow)->m_address == address)
        {
            pWriteEnableBitData = pCurrentRow;
            isNextBitData = true;
            break;
        }
        ++pCurrentRow;
    }
    
    return isNextBitData;
}


void CSCWriteEnableBitMap::removeWriteEnableBits(    
    IN const CSCWriteEnableBitData& writeEnableBitInfo,
    IN OUT csc::UINT32& data
)
{
#ifdef OLD_DEBUG
    cout << "removeEBits_web>>>" << endl;
#endif
    csc::UINT32 eBitData = (1 << writeEnableBitInfo.m_enableBitNumber);

#ifdef OLD_DEBUG
    cout << "\t" << "eBitData=0x" << hex << eBitData << dec << endl;
    cout << "\t" << "inversed eBitData=0x" << hex << (~eBitData) << dec << endl;
    cout << "\t" << "old data=0x" << hex << data << dec << endl;
#endif

    data &= (~eBitData);

#ifdef OLD_DEBUG
    cout << "\t" << "changed data=0x" << hex << data  << dec << endl;
#endif
}

std::ostream& operator<<( std::ostream& out, const CSCWriteEnableBitData& obj )
{
    out << "WriteEnableBitData:"<< " address=0x" << std::hex << obj.m_address << std::dec << " enableBitNumber=" << obj.m_enableBitNumber 
        << " enabledBitStart=" << obj.m_enabledBitStart << " enabledBitEnd=" << obj.m_enabledBitEnd << std::endl;

    return out;
}

WriteEnableBitData writeEnableBitMap[] =
{
    //IC
        //DCRNG
        //PE
    {0xD00400,  1,  0,  0,  1},   //IC_PE_PMU_RNG_CTL
    {0xD00400,  3,  2,  2,  1},   //  "-"
            //Central Registers
    {0xC001C0,  1,  0,  0,  1},   //PE_CENT_MNTR
    {0xC001C0,  3,  2,  2,  1},   //  "-"
    {0xC001C4,  1,  0,  0,  1},   //PE_CPU_FORCE
    {0xC001C4,  3,  2,  2,  1},   //  "-"
    {0xC001C4,  5,  4,  4,  1},   //  "-"
    {0xC0035C,  4,  0,  3,  1},   //PE_MID_DAC_CAL
    {0xC0035C,  8,  5,  7,  1},   //  "-"
    {0xC0035C, 11,  9, 10,  1},   //  "-"
    {0xC001C8,  2,  0,  1,  1},   //PE_PLL
    {0xC001C8,  5,  3,  4,  1},   //  "-"
    {0xC001C8,  8,  6,  7,  1},   //  "-"
    {0xC001C8, 10,  9,  9,  1},   //  "-"
    {0xC00358,  6,  0,  5,  1},   //PE_UPPER_DAC_CAL
    {0xC00358, 12,  7, 11,  1},   //  "-"
    {0xC00358, 15, 13, 14,  1},   //  "-"
            //Comparator Register
    {0xC00144,  4,  0,  3,  1},   //PE_COMP_A_DSK
    {0xC00144,  7,  6,  6,  1},   //  "-"
    {0xC00144, 13,  8, 12,  1},   //  "-"
    {0xC00144, 15, 14, 14,  1},   //  "-"
    {0xC00148,  5,  0,  4,  1},   //PE_COMP_A_FEAD
    {0xC00148,  8,  7,  7,  1},   //  "-"
    {0xC0014C,  4,  0,  3,  1},   //PE_COMP_B_DSK
    {0xC0014C,  7,  6,  6,  1},   //  "-"
    {0xC0014C, 13,  8, 12,  1},   //  "-"
    {0xC0014C, 15, 14, 14,  1},   //  "-"
    {0xC00150,  5,  0,  4,  1},   //PE_COMP_B_FEAD
    {0xC00150,  8,  7,  7,  1},   //  "-"
    {0xC00140,  2,  0,  1,  1},   //PE_COMP_CFG
    {0xC00140,  5,  4,  4,  1},   //  "-"
    {0xC00140,  7,  6,  6,  1},   //  "-"
    {0xC00140, 10,  8,  9,  1},   //  "-"
    {0xC00140, 15, 14, 14,  1},   //  "-"
    {0xC00154,  6,  0,  5,  1},   //PE_COMP_CFG
    {0xC00154,  8,  7,  7,  1},   //  "-"
            //Driver Register
    {0xC0010C,  4,  0,  3,  1},   //PE_D_DSK
    {0xC0010C,  7,  6,  6,  1},   //  "-"
    {0xC0010C, 13,  8, 12,  1},   //  "-"
    {0xC0010C, 15, 14, 14,  1},   //  "-"
    {0xC00110,  4,  0,  3,  1},   //PE_D_FEAD
    {0xC00110,  7,  6,  6,  1},   //  "-"
    {0xC00110, 13,  8, 12,  1},   //  "-"
    {0xC00110, 15, 14, 14,  1},   //  "-"
    {0xC00104,  3,  0,  2,  1},   //PE_DRV_CFG
    {0xC00104,  5,  4,  4,  1},   //  "-"
    {0xC00104,  7,  6,  6,  1},   //  "-"
    {0xC00104, 11, 10, 10,  1},   //  "-"
    {0xC00104, 15, 13, 14,  1},   //  "-"
    {0xC00108,  1,  0,  0,  1},   //PE_DRV_CNTL
    {0xC00108,  3,  2,  2,  1},   //  "-"
    {0xC00108,  5,  4,  4,  1},   //  "-"
    {0xC00108,  7,  6,  6,  1},   //  "-"
    {0xC00108, 11, 10, 10,  1},   //  "-"
    {0xC00108, 13, 12, 12,  1},   //  "-"
    {0xC00108, 15, 14, 14,  1},   //  "-"
    {0xC00100,  2,  0,  1,  1},   //PE_DRV_DIN_T
    {0xC00100,  5,  3,  4,  1},   //  "-"
    {0xC00100,  7,  6,  6,  1},   //  "-"
    {0xC00100,  9,  8,  8,  1},   //  "-"
    {0xC0011C,  4,  0,  3,  1},   //PE_DRV_DOUT_T
    {0xC0011C,  9,  5,  8,  1},   //  "-"
    {0xC0011C, 14, 10, 13,  1},   //  "-"
    {0xC00114,  4,  0,  3,  1},   //PE_EN_DSK
    {0xC00114,  7,  6,  6,  1},   //  "-"
    {0xC00114, 13,  8,  8,  1},   //  "-"
    {0xC00114, 15, 14, 14,  1},   //  "-"
    {0xC00118,  4,  0,  3,  1},   //PE_EN_FEAD
    {0xC00118,  7,  6,  6,  1},   //  "-"
    {0xC00118, 13,  8, 12,  1},   //  "-"
    {0xC00118, 15, 14, 14,  1},   //  "-"
            //PPMU Register
    {0xC00180,  1,  0,  0,  1},   //PE_PPMU_CFG
    {0xC00180,  3,  2,  2,  1},   //  "-"
    {0xC00180,  5,  4,  4,  1},   //  "-"
    {0xC00180,  7,  6,  6,  1},   //  "-"
    {0xC00180,  9,  8,  8,  1},   //  "-"
    {0xC00180, 11, 10, 10,  1},   //  "-"
    {0xC00180, 13, 12, 12,  1},   //  "-"
    {0xC0018C,  4,  0,  3,  1},   //PE_PPMU_DIAG
    {0xC0018C,  7,  6,  6,  1},   //  "-"
    {0xC00188,  1,  0,  0,  1},   //PE_PPMU_EXT_F_S
    {0xC00188,  3,  2,  2,  1},   //  "-"
    {0xC00188,  5,  4,  4,  1},   //  "-"
    {0xC00188,  7,  6,  6,  1},   //  "-"
    {0xC00184,  8,  0,  7,  1},   //PE_PPMU_IR
    {0xC00190,  2,  0,  1,  1},   //PE_PPMU_VR
    {0xC00190,  5,  3,  4,  1},   //  "-"
    {0xC00190,  8,  6,  7,  1},   //  "-"
        //System
    {0x800208,  8,  0,  0,  1},   //IC_BI_EVENT_IN_CTRL
    {0x800208,  9,  1,  1,  1},   //  "-"
    {0x800208, 10,  2,  2,  1},   //  "-"
    {0x800208, 11,  3,  3,  1},   //  "-"
    {0x800208, 12,  4,  4,  1},   //  "-"
    {0x800208, 13,  5,  5,  1},   //  "-"
    {0x800208, 14,  6,  6,  1},   //  "-"
    {0x800208, 15,  7,  7,  1},   //  "-"
    {0x80020C,  8,  0,  0,  1},   //IC_BI_EVENT_OUT_CTRL
    {0x80020C,  9,  1,  1,  1},   //  "-"
    {0x80020C, 10,  2,  2,  1},   //  "-"
    {0x80020C, 11,  3,  3,  1},   //  "-"
    {0x80020C, 12,  4,  4,  1},   //  "-"
    {0x80020C, 13,  5,  5,  1},   //  "-"
    {0x80020C, 14,  6,  6,  1},   //  "-"
    {0x80020C, 15,  7,  7,  1},   //  "-"

    // to review
    {0x800500,  7,  0,  6,  1},   //IC_OMNI_URAM_INIT_CSR
    {0x800084,  7,  0,  4,  1},   //IC_SF_PIPE_DPTH
    {0x800084, 15,  8, 12,  1},   //  "-"
    {0x800210,  7,  0,  3,  1},   //IC_VMC0_EVENT_IO_CTRL
    {0x800210, 15,  8, 11,  1},   //  "-"
    {0x800210, 23, 16, 19,  1},   //  "-"
    {0x800210, 31, 24, 27,  1},   //  "-"
    {0x800218,  7,  0,  3,  1},   //IC_VMC1_EVENT_IO_CTRL
    {0x800218, 15,  8, 11,  1},   //  "-"
    {0x800218, 23, 16, 19,  1},   //  "-"
    {0x800218, 31, 24, 27,  1},   //  "-"
            //32Meg
    {0xA0007C, 15, 14, 14,  1},   //IC_FIFO_STATUS
        //Top
    {0xA00000,  8,  0,  7,  1},   //IC_BUS_CFG
    //MCFPGA
        //VMC_CAPTURE
    {0x805200,  7,  0,  6,  1},   //VMC_CGEN_CSR
    {0x805250,  7,  0,  6,  1},   //VMC_CGEN_DES0
    {0x805250, 15,  8, 14,  1},   //  "-"
    {0x805250, 19, 16, 18,  1},   //  "-"
    {0x805258,  7,  0,  6,  1},   //VMC_CGEN_DES1
    {0x805258, 15,  8, 14,  1},   //  "-"
    {0x805258, 19, 16, 18,  1},   //  "-"
    {0x805260,  7,  0,  6,  1},   //VMC_CGEN_DES2
    {0x805260, 15,  8, 14,  1},   //  "-"
    {0x805260, 19, 16, 18,  1},   //  "-"
    {0x805268,  7,  0,  6,  1},   //VMC_CGEN_DES3
    {0x805268, 15,  8, 14,  1},   //  "-"
    {0x805268, 19, 16, 18,  1},   //  "-"
    {0x805240,  5,  0,  4,  1},   //VMC_CGEN_DES_CSR
    {0x805240,  7,  6,  6,  1},   //  "-"
    {0x805230,  7,  0,  2,  1},   //VMC_CGEN_INPUT_FILTER_CSR
    {0x805230, 15,  8, 11,  1},   //  "-"
    {0x805230, 23, 16, 21,  1},   //  "-"
    {0x805020,  7,  0,  6,  1},   //VMC_CLC_CSR
    {0x805104,  7,  0,  6,  1},   //VMC_CSC_CSR
    {0x805300, 15,  0, 14,  1},   //VMC_DCM_CSR
    {0x805300, 19, 16, 18,  1},   //  "-"
        //VMC_CMM
            //32Meg
    {0x805FAC, 15,  6,  7,  1},   //VMC_CMM_CSR - has zero
    {0x805FAC, 15,  0,  5,  0},   //  "-"
        //VMC_SCAN
    {0x803100,  7,  0,  6,  1},   //VMC_SCAN_CSR
        //VMC_SEQ
    {0x802000,  7,  0,  6,  1},   //VMC_VGEN_CSR
    {0x802000, 12, 11, 11,  1},   //  "-"
    {0x802000, 14, 13, 13,  1},   //  "-"
    {0x802000, 22, 20, 21,  1},   //  "-"
    {0x802000, 27, 24, 26,  1},   //  "-"
    {0x802020,  7,  0,  6,  1},   //VMC_VGEN_LOCAL_CTRLR
    {0x802020, 23, 16, 22,  1},   //  "-"
        //VMC_SYS
    {0x805434,  3,  0,  2,  1},   //VMC_RTE_IN_CSR0
    {0x805434,  7,  4,  6,  1},   //  "-"
    {0x805434, 11,  8, 10,  1},   //  "-"
    {0x805434, 15, 12, 14,  1},   //  "-"
    {0x805430,  7,  0,  6,  1},   //VMC_RTE_IO_CTRL
    {0x805430, 15,  8, 14,  1},   //  "-"
    {0x805430, 23, 16, 22,  1},   //  "-"
    {0x805430, 31, 24, 30,  1},   //  "-"
        //VMC_VLOAD
    {0x804080,  7,  0,  6,  1},   //VMC_VLC_CSR
    {0x804014,  7,  0,  6,  1},   //VMC_VLD_CSR
        //VMC_VMM
            //32Meg
    {0x804F5C, 15,  6,  7,  1},   //VMC_VMM_CSR - has zero
    {0x804F5C, 15,  0,  5,  0},   //  "-"
    //BI
        //System
    {0x0001E0,  7,  4,  6,  1},   //BI_JTAG_CSR
    {0x000048, 15,  0, 14,  1},   //BI_PWR_CTRL
    {0x000048, 31, 16, 30,  1},   //  "-"
    {0x000008, 13, 12, 12,  1},   //BI_RST
        //Trigger
    {0x0000D4, 12,  0,  0,  1},   //BI_BP_EVENT_CTRL
    {0x0000D4, 13,  1,  1,  1},   //  "-"
    {0x0000D4, 14,  2,  2,  1},   //  "-"
    {0x0000D4, 15,  3,  3,  1},   //  "-"
    {0x0000D4, 16,  4,  4,  1},   //  "-"
    {0x0000D4, 17,  5,  5,  1},   //  "-"
    {0x0000D4, 18,  6,  6,  1},   //  "-"
    {0x0000D4, 19,  7,  7,  1},   //  "-"
    {0x0000DC, 12,  0,  0,  1},   //BI_BP_EVENT_LPBK
    {0x0000DC, 13,  1,  1,  1},   //  "-"
    {0x0000DC, 14,  2,  2,  1},   //  "-"
    {0x0000DC, 15,  3,  3,  1},   //  "-"
    {0x0000DC, 16,  4,  4,  1},   //  "-"
    {0x0000DC, 17,  5,  5,  1},   //  "-"
    {0x0000DC, 18,  6,  6,  1},   //  "-"
    {0x0000DC, 19,  7,  7,  1},   //  "-"
    {0x0000CC,  7,  0,  6,  1},   //BI_EVENT_CSR
    {0x0000D0, 12,  0,  0,  1},   //BI_IC_EVENT_CTRL
    {0x0000D0, 13,  1,  1,  1},   //  "-"
    {0x0000D0, 14,  2,  2,  1},   //  "-"
    {0x0000D0, 15,  3,  3,  1},   //  "-"
    {0x0000D0, 16,  4,  4,  1},   //  "-"
    {0x0000D0, 17,  5,  5,  1},   //  "-"
    {0x0000D0, 18,  6,  6,  1},   //  "-"
    {0x0000D0, 19,  7,  7,  1},   //  "-"
    {0x0000D8, 12,  0,  0,  1},   //BI_IC_EVENT_LPBK
    {0x0000D8, 13,  1,  1,  1},   //  "-"
    {0x0000D8, 14,  2,  2,  1},   //  "-"
    {0x0000D8, 15,  3,  3,  1},   //  "-"
    {0x0000D8, 16,  4,  4,  1},   //  "-"
    {0x0000D8, 17,  5,  5,  1},   //  "-"
    {0x0000D8, 18,  6,  6,  1},   //  "-"
    {0x0000D8, 19,  7,  7,  1},   //  "-"
    {0x000148,  5,  0,  4,  1},   //BI_TRG_BKPL
    {0x000148,  9,  8,  8,  1},   //  "-"
    {0x000148, 20, 16, 19,  1},   //  "-"
    {0x000148, 23, 24, 31,  1},   //  "-" the bits under control are located to the left of the Write-Enable bit.
};


std::ostream& operator<<( std::ostream& out, const WriteEnableBitData& obj )
{
    SKIP_DATAMAP_NOTUSED_WARNING;
    
    out << "WriteEnableBitData:"<< " address=0x" << std::hex << obj.m_address << std::dec << " enableBitNumber=" << obj.m_enableBitNumber 
        << " enabledBitStart=" << obj.m_enabledBitStart << " enabledBitEnd=" << obj.m_enabledBitEnd << std::endl;

    return out;
}

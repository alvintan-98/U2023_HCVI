#include "CSCRegSimRegister.h"
#include "CDPIN96RegDef.h"
#include "climits"

#include "DPinSimEntry.h"

#include <cstring>
#include <cstdint>

using namespace std;
using namespace csc;

CSCWriteEnableBitMap RegSimManager::m_writeEnableBitMap;

bool RegSimManager::m_isDpin96AttribInitialized = false;

/*>>Shift chipType by 24 bits and OR it with 24-bit address; 
    current MaxRegisterAddress is 0xD00400 which is smaller then 24 bit-length
    <<*/
csc::UINT32 RegSimManager::MaxRegisterMinBitCount = 24;//TODO: this value is better to calculate dynamically
csc::UINT32 RegSimManager::m_maxBIAddress = (0x800000 >> 2);//chek thic value at runtime

#ifdef OLD_DEBUG
csc::UINT32 RegSimManager::m_total32BitDataCount = 0;
#endif

//---------------------------------------------------------------------------------
// Low dependency static entry methods.
namespace LTXC { namespace Diamond { 

void DPinSimEntry::RegisterInstrument(const Core::InstrumentInfo &iInfo)
{
	RegSimManager::getInstance().RegisterDPin(0, iInfo.getSlotId());
}

void DPinSimEntry::writeDPinReg(const Core::InstrumentInfo &iInfo, int page, int addr, const int *data, int size)
{
	RegSimManager::getInstance().write(0, iInfo.getSlotId(), addr, (const csc::UINT32*)data, size, page);
}

void DPinSimEntry::readDPinReg(const Core::InstrumentInfo &iInfo, int page, int addr, int *data, int size)
{
	RegSimManager::getInstance().read(0, iInfo.getSlotId(), addr, (csc::UINT32*)data, size, page);
}
}}
//---------------------------------------------------------------------------------

RegSimManager& RegSimManager::getInstance()
{
	static RegSimManager *instance = new RegSimManager;

	return *instance;
}

csc::UINT32 RegSimManager::removeBIAddressShift( csc::UINT32 addr )
{
    if( 0 == addr )
    {
        return 0;
    }

#ifdef OLD_DEBUG
    if( 0x3 & addr )
    {
        cout << "ASSERT removeBIAddressShift()"
            << "lowest two bits are not 0s:"
            << " addr=" << hex << (int)addr << dec 
            << endl;
    }
#endif

    //Find definition of siftind addresses left by 2 bits
    addr >>= 2;

#ifdef OLD_DEBUG
    if( 0 == addr )
    {
        cout << "ASSERT removeBIAddressShift() address has become 0" << endl;
    }
#endif

    //return reference of input reference argument, safe to do
    return addr;
}

csc::UINT32 RegSimManager::addBIAddressShift( csc::UINT32 addr )
{
    return ( addr << 2 );
}

RegSimManager::RegSimManager()
    :m_actPropMgr( ActionPropagationManager::getInstance() ),
    m_DRAMs( RegSimDRAMs::getInstance() ) 
{   
}

void RegSimManager::InitializeDpin96Board( 
    unsigned short module, 
    unsigned short slot
)
{   
    InitializeDpin96Registers( module, slot );
    RegSimDRAMs::getInstance().addDRAM( module, slot );
    //initBoardMemories should be called only after InitializeDpin96Registers, where boardList is inited
    //initBoardMemories();
    //initSpecialRegisters();    
}

bool RegSimManager::findAttribute( csc::UINT32 uniqueRegAddr, RegAttribute*& pAttribute ) 
{
    std::vector< RegAttribute* >::iterator iterAttrib;

    for(    iterAttrib = m_attrubutes.begin();
            iterAttrib != m_attrubutes.end();
            ++iterAttrib
    )
    {
        if( uniqueRegAddr == (*iterAttrib)->getUniqueAddress() )
        {
            pAttribute = *iterAttrib;
            return true;
        }
    }
    
    return false;
}

void RegSimManager::InitializeDpin96Attributes()
{
#ifdef OLD_DEBUG
    cout << "RegSimManager::InitializeDpin96Attributes() >>>" << endl;
#endif

    /*
            The function initialize m_mapAddressToAttrubute;
    */
    for(   uintptr_t i = 0;
            i < NUM_RtAddress;
            ++i 
    )
    {
        const RegisterDesc* pRegDesc;
                    
            
        pRegDesc = &datamap[i];        
        //>>
        if( 0 == pRegDesc->address )
        {
#ifdef OLD_DEBUG
            cout << "Invalid"
                << " genericRegAddr="<< hex << (int)(pRegDesc->address) << dec
                << " name=" << pRegDesc->name 
                << endl;
#endif
            continue;
        }
        //<<
        if( ASICS == pRegDesc->section )
        {
            //ASICS registers are not supported, because their read/write operations are extended to BROADCAST_ALL in the Service layer
            continue;
        }
        
        //>>Register with matching addresses
        /*There are registers with matching addresses. The Address collision is cauesed by old "MC_reg_name" and 
        new "VMC_reg_name" versions. There is also one case when two registers defined with different name but 
        with identical descriprions == i VMC_CMM_MSK and VMC_CMM_MSK0. 
        This block is to exclude these cases and leave one-to-one relation of address to it mapping.
        */
        RtAddress r = (RtAddress)i;
        
        if( R_VMC_CMM_MSK0 == r ||
            R_MC_FW_REV == r ||
            R_MC_RST == r ||
            R_MC_SM_SEL == r ||
            R_MC_SM_SIZE == r ||
            R_MC_DM_ADD_START_SCAN == r ||
            R_MC_DBUG_SEL == r ||
            R_MC_SM_ADD_MIN_LD == r ||
            R_MC_SM_ADD_MAX == r ||
            R_MC_SM_ADD_MIN == r ||
            R_MC_SM_STAT == r ||
            R_MC_PARITY == r ||
            R_MC_LABEL2CACHE_MEMORY_VEC_DRAM_ADD == r ||
            R_MC_ADD2LABEL_ASSOC_MEMORY_OMNI_ADD == r ||
            R_MC_ADD2LABEL_ASSOC_MEMORY_LABEL == r                        
        )
        {
            //skip
            continue;
        }
        //<<

        //Allocate RegisterDescExt object        
        //The pDescExt->address will be page indipendent, unique value, the genericRegAddr is genetic and could be non unique
        RegisterDescExt* pDescExt = new RegisterDescExt( *pRegDesc );
        csc::UINT32 uniqueRegAddr = pDescExt->getUniqueAddress();

#ifdef OLD_DEBUG
        cout << "RegSimManager::InitializeDpin96Attributes() " << static_cast<const RegisterDescExt&>(*pDescExt) << endl;
#endif

        //find all WriteEnableBitData items of the current register-address and add them to the pDescExt
        //Must be initialized to 0
        //const WriteEnableBitData* pWriteEnableBitData = 0;
        vector<CSCWriteEnableBitData*>::const_iterator iter;

        m_writeEnableBitMap.setToNull( iter );
        //iterate on all EnableBitData items of the current register-address and add them to the pDescExt
        while( true == m_writeEnableBitMap.findNext( uniqueRegAddr, iter ) )
        {
/*
#ifdef OLD_DEBUG
            cout << "Register " << pRegDesc->name << "(0x"<< hex << uniqueRegAddr xxx << dec << ") has WriteEnableBit data:" <<  " eBit=" << pWriteEnableBitData->m_enableBitNumber 
                << " wBits[" << pWriteEnableBitData->m_enabledBitStart << ", " << pWriteEnableBitData->m_enabledBitEnd << "]" << endl;
#endif
*/
            pDescExt->addEnableBitData( *iter );
        }

        RegAttribute* pAttribute = 0;
        bool isAdded = false;
        if( true == findAttribute( uniqueRegAddr, pAttribute ) )
        {
            //addBitField will decide weather the pDescExt is base or bit-field attribute
            isAdded = pAttribute->addBitField( pDescExt );  
        }
        
        if( false == isAdded )
        {
            //if the object is not bit-field or not found,  create a new attribute object and add the current DescExt
            pAttribute = new RegAttribute( pDescExt );  
            
            //>>add new create attribute to the list
            m_attrubutes.push_back( pAttribute );
            //<<
        }
        //<<
        
        //>>add the attribute to the m_mapNameToAttrubute
        m_mapNameToAttrubute[ pDescExt->name ] = pAttribute;
        //<<
    }
}

void RegSimManager::InitializeDpin96Registers(
    unsigned short module, 
    unsigned short slot
)
{
    /*
    The function initiaizes all board-registers
    */

#ifdef OLD_DEBUG
    cout << "RegSimManager::InitializeDpin96Registers()>>>" << endl;
#endif


    csc::UINT16 boardID;
    if( false == RegSimManager::getBoardID( (csc::UINT16)module, (csc::UINT16)slot, boardID ) )
    {
#ifdef OLD_DEBUG
        cout << "\t" << "Failed to get bourdID: module=" << (int)module << " slot=" << (int)slot << endl;
#endif
        throw "RegSimManager::InitializeDpin96Registers() design issue";
    }

#ifdef OLD_DEBUG
    cout << "\t" << "Successfully get boardID="<< (int)boardID << " module=" << (int)module << " slot=" << (int)slot << " from CSCInstrumentInfoImp."<< endl;
#endif

    //>>allocate BI memory per board        
    m_boardToBISpaceMap[ boardID ] = new BulkMemory32BitWord( m_maxBIAddress );
    //<<allocate BI memory per board
            
    //>>create local instance of mapAddressToRegisters
    //add the instance to the board-map
    MapNameToRegister mapNameToRegisters;
    m_mapBoardToNameToRegisters[ boardID ] = mapNameToRegisters;
    MapNameToRegister& refMapNameToRegister = (m_mapBoardToNameToRegisters.find( boardID )->second);
    //<<
    
    MapAddressToRegister& refAddressToParentRegisters = m_mapBoardToAddressToParentRegisters[ boardID ];
    //iterate on all attributes
    std::map< std::string, RegAttribute* >::const_iterator iterName;
    for(    iterName = m_mapNameToAttrubute.begin();
            iterName != m_mapNameToAttrubute.end();
            ++iterName
    )
    {    
#ifdef DEBUG_REGPARENT
        cout << "Current name=" << iterName->first << endl;
#endif   
        //>>skip current regname processing if it is already added: this could be onli if current name belongs to bitfield register
        if( refMapNameToRegister.end() != refMapNameToRegister.find( iterName->first ) )
        {
            //skip current bit-field processing, because it is in the map
            continue;
        }            
        //<<

        //TODO: for future, find dumper object and pass to Register constructor
        //create a register-instance with the current attribute, iterName->second,  
        //which contains a non-bit-field and all bit-field descriptions
        Register* pRegister = new Register(
                                    iterName->second
                                    , module
                                    , slot
                                    /*, 0 - to use default dumper */
                                );

        refAddressToParentRegisters.insert( 
                std::make_pair( pRegister->getUniqueAddress(), pRegister ) 
            );
        
        //>>address register to name-to-register map
        refMapNameToRegister[ pRegister->getName() ] = pRegister;
        
#ifdef DEBUG_REGPARENT
        cout << "New register entry in m_mapBoardToNameToRegisters:"
            << " boardID=" << (unsigned int)boardID
            << *(m_mapBoardToNameToRegisters[ boardID ].find( pRegister->getName() )->second)
            << endl;
        //<<
#endif            
        
        //>>add all bitfields to the board-name map; because all bitfileds are 32-bit values, all should have the same pointer to register
        const std::vector<const RegisterDescExt* >& bitFields = pRegister->getBitFields();
        std::vector<const RegisterDescExt* >::const_iterator iterBitField;
        
        for(    iterBitField = bitFields.begin();
                iterBitField != bitFields.end();
                ++iterBitField
        )
        {
            refMapNameToRegister[(*iterBitField)->name] = pRegister;  
            
#ifdef DEBUG_REGPARENT
            cout << "Added bitfield name=" << (*iterBitField)->name << endl;

            cout << "New register entry in m_mapBoardToNameToRegisters:"
                << " boardID=" << (unsigned int)boardID
                << *(m_mapBoardToNameToRegisters[ boardID ].find( (*iterBitField)->name)->second)
                <<
                endl;
#endif      
        }
        //<<        
    }

    initializeDpin96RegisterMemories( module, slot );
    
#ifdef OLD_DEBUG
        cout << "RegSimManager::InitializeDpin96Registers()<<<" << endl;
#endif
    //throw "";
}

void RegSimManager::initializeDpin96RegisterMemories(
    unsigned short module, 
    unsigned short slot
)
{
#ifdef OLD_DEBUG
        cout << "RegSimManager::initializeDpin96RegisterMemories() >>>" << endl;
#endif

    //>>Iterate on all boards and all registers per-board and call initMemory with isForse = FALSE param
    std::map< csc::UINT16, MapAddressToRegister >::iterator iterBoard;
    MapAddressToRegister::iterator iterAddress;

    csc::UINT16 boardId;
    if( false == RegSimManager::getBoardID( (csc::UINT16)module, (csc::UINT16)slot, boardId ) )
    {
        throw "Design issue";
        return;
    }

    iterBoard = m_mapBoardToAddressToParentRegisters.find( boardId );
    if( m_mapBoardToAddressToParentRegisters.end() == iterBoard )
    {
        throw "Design issue";
        return;
    }


    for(    iterAddress = iterBoard->second.begin(); 
            iterAddress != iterBoard->second.end();
            ++iterAddress 
    )
    {
        iterAddress->second->initMemory();
    }
    //<<
#ifdef OLD_DEBUG
    cout << "<<< RegSimManager::initializeDpin96RegisterMemories()" << endl;    
#endif    
}

csc::UINT32  RegSimManager::GetUniqueRegAddressByChipType( ChipType chipType, csc::UINT32 genericAddress ) 
{
    /*>>Shift chipType by 24 bits and OR it with 24-bit address; 
    current MaxRegisterAddress is 0xD00400 which is smaller then 24 bit-length
    <<*/
    if( ChipType_OMNI != chipType 
        && ChipType_IC != chipType
        && ChipType_MC != chipType
    )
    {           
        /*This means that the page was originaly eighter BI or ASICS; all ASICS register actions should not processed 
        by RegSim module, but should be extended to BROADCAST_ALL operation at Service layer. The only left choice is, 
        that the address is BI register addres. All BI register address are used as absolute values, thus should 
        not be modified. 
        Here address conflict with OMNI registers( OMNI register prefixes are also 0, so used as abolute values as BI) 
        is not possible, because smallest OMNI register address is 0x800000 and all BI addresses should be smaller 
        then 0x800000
        */
        return genericAddress;
    }

    return ( ( ( chipType & 0x1F ) << MaxRegisterMinBitCount ) | ( genericAddress & 0xFFFFFF ) );
}

void RegSimManager::GetChipParams( 
    IN RegPage page, 
    OUT ChipType& chipType, 
    OUT ChipId& chipId 
)
{
    //chipId value is stored in bits D0-1
    chipId = static_cast<ChipId>( (page & 0x3) );
    //chipType value is stored in bits D2-4
    chipType = static_cast<ChipType>( (page >> 2) & 0x7 );
}

csc::UINT32  RegSimManager::GetUniqueRegAddress( csc::BYTE rt_section, csc::UINT32 genericAddress ) 
{
    ChipType chipType;

    switch( rt_section ) 
    {
    case OMNI:
        {
            chipType = ChipType_OMNI;
        }
        break;
    case MCFPGA:
        {
            chipType = ChipType_MC;
        }
        break;
    case IC:
        {
            chipType = ChipType_IC;
        }
        break;
    case BI:
        {
            //For BI section absolute addsress values should be used
            return genericAddress;
        }
        break;
    case ASICS:
        {
#ifdef OLD_DEBUG
            cout << "ASSERT: ASICS registers are not supported section=" << (int)rt_section << endl;
#endif            
            throw "ASICS registers are not supported";
        }
        break;
    default:
#ifdef OLD_DEBUG    
        cout << "ASSERT: not supported section=" << (int)rt_section << endl;
#endif                    
        throw "Unknown register section";
        return 0;
    }

    return GetUniqueRegAddressByChipType( chipType, genericAddress );
}

csc::UINT32 RegSimManager::GetGenericRegAddress( csc::UINT32 uniqueAddress )
{
    //Return lowest 24-bits
    return ( uniqueAddress & 0xFFFFFF );
}

csc::UINT32 RegSimManager::GetGenericPCIRegAddress( csc::UINT32 uniqueAddress )
{
    return ( GetGenericRegAddress( uniqueAddress ) << 2 );
}

void RegSimManager::actionBIPage( 
    IN bool isRead,
    IN csc::UINT16 boardID,
    IN OUT csc::UINT32& data
)
{
    csc::UINT32 biPageRegAddress;    

    
    biPageRegAddress = removeBIAddressShift( A_BI_PAGE );
    if( isRead )
    {
        m_boardToBISpaceMap[ boardID ]->read( biPageRegAddress, &data, 1 );
    }
    else
    {
        m_boardToBISpaceMap[ boardID ]->write( biPageRegAddress, &data, 1 );
    }
}

RegSimManager::~RegSimManager()
{   
	// Now free m_mapBoardToAddressToParentRegisters.

    std::map< csc::UINT16, MapAddressToRegister >::iterator iterBoard;
    
    for(    iterBoard = m_mapBoardToAddressToParentRegisters.begin();
            iterBoard != m_mapBoardToAddressToParentRegisters.end();
            ++iterBoard )
    {
    	MapAddressToRegister::iterator iterRegAddress;

        for(    iterRegAddress = iterBoard->second.begin();
                iterRegAddress != iterBoard->second.end();
                ++iterRegAddress
        )
        {
            delete iterRegAddress->second;
        }
        
        //clear current MapNameToRegister
        iterBoard->second.clear();
    }
    //clear m_mapBoardToAddressToParentRegisters
    m_mapBoardToAddressToParentRegisters.clear();
    //<<
 
    //>>free  attrinute vector
    std::vector<  RegAttribute* >::iterator iterAttr;  
    
    for(    iterAttr = m_attrubutes.begin();
            iterAttr != m_attrubutes.end();
            ++iterAttr
    )
    {
#ifdef DEBUG_ALLOC        
            cout << "RegSimManager::~RegSimManager(): Going to free attribute"
                << (**iterAttr)
                << endl;
#endif     

        delete (*iterAttr);
    }
    
    m_attrubutes.clear();
    //<<free  attrinute vector
    
    
    //>>free non-DPIN96 memories
    std::map< csc::UINT16, AssocciativeMemory* >::iterator iterNonDPIN96Mem;

    for(    iterNonDPIN96Mem = m_nonDPIN96MemoryMap.begin();
            iterNonDPIN96Mem != m_nonDPIN96MemoryMap.end();
            ++iterNonDPIN96Mem
    )
    {
#ifdef DEBUG_ALLOC        
            cout << "RegSimManager::~RegSimManager(): Going to free non-DPIN96 memory"
                << " boardId=" << (int)iterNonDPIN96Mem->first
                << endl;
#endif     
        delete iterNonDPIN96Mem->second;
    }
    
    m_nonDPIN96MemoryMap.clear();
    //<<free non-DPIN96 memories
}

bool RegSimManager::RegisterDPin( 
    unsigned short module 
	, unsigned short slot 
)
{
	//>>init instrumentType specific attributes
	if( false == m_isDpin96AttribInitialized ) {
		m_isDpin96AttribInitialized = true;
		InitializeDpin96Attributes();
	} 
	//<<
   
	InitializeDpin96Board( module, slot );

	return true;
}

bool RegSimManager::getRegister(
    IN csc::UINT16 boardID,
    IN csc::UINT32 uniqueRowRegAddr,
    OUT Register*& pReg,
    OUT csc::UINT32& addressOffset
) const
{
    bool retValue = false;
    std::map< csc::UINT16, MapAddressToRegister >::const_iterator iterBoard;
    MapAddressToRegister::const_iterator iterAddress;
    
    //extra, because the function's error code should be cheked first; added to get crushes on debugging
    pReg = 0;
    
    iterBoard = m_mapBoardToAddressToParentRegisters.find( boardID );
    if( m_mapBoardToAddressToParentRegisters.end() == iterBoard )
    {
        return false;
    }

    iterAddress = iterBoard->second.lower_bound( uniqueRowRegAddr );
    if( iterBoard->second.end() != iterAddress 
        && iterAddress->first == uniqueRowRegAddr
    )
    {
        /*The m_mapBoardToAddressToParentRegisters is multimap, so is is possible to have several Register
        objects under the same address. These objects related to each other as parrent to child.
        Which of them will be returned, does not matter, beacuse 
            1) no size checking and
            2) no data masking
        are done.            
        */
        pReg = iterAddress->second;
        addressOffset = 0;
        retValue = true;
    }
    else
    {
        //NOTE: The code bellow will be executed only if regDump will request to dump memory by address and 
        //not by register name!
        
        //the requested address is not in the map. Try to find the register going back from the returned iterator 
        //>>go back by one element: for shure the map is not empty and it is safe to do that
        --iterAddress;
        //<<
        
        //>>If the register has parent, get it to return top-most register that surround the requested address
        const Register* pLastReg = iterAddress->second->getParent();        
        //<<
        
        csc::UINT32 address = pLastReg->getUniqueAddress() ;
        csc::UINT32 size = pLastReg->getDataSize();
        
        if( uniqueRowRegAddr >= address
            &&  uniqueRowRegAddr <= address + size
        )
        {
            pReg = const_cast< Register* > ( pLastReg );
            addressOffset = uniqueRowRegAddr - address;
            retValue = true;            
        }
    }
    
    return retValue;
}

bool RegSimManager::getBoardID(
    IN csc::UINT16 module,
    IN csc::UINT16 slot,
    OUT csc::UINT16& boardID
)
{
	boardID = slot;
    return (  module == 0 && slot <= 127 );
}

bool RegSimManager::isDpin96BoardId(
    IN csc::UINT16 boardId
)const
{
    return ( m_mapBoardToAddressToParentRegisters.end() != m_mapBoardToAddressToParentRegisters.find( boardId ) );
}

bool RegSimManager::getDpin96BoardID(
    IN csc::UINT16 module,
    IN csc::UINT16 slot,
    OUT csc::UINT16& boardID
)const
{
    if( false == RegSimManager::getBoardID( module, slot, boardID ) )
    {
        return false;
    }
    
    if( false == isDpin96BoardId( boardID ) )
    {
#ifdef OLD_DEBUG
        cout << "Non-DPIN96 board access: module="<< (int)module << " slot=" << (int)slot << endl;
#endif

        return false;
    }

    return true;
}
  
unsigned int RegSimManager::getAllBoardIDs( 
    std::vector<csc::UINT16>& boardIDs 
)const
{
    boardIDs.clear();

    std::map< csc::UINT16, MapAddressToRegister >::const_iterator iter;
    
    for(    iter = m_mapBoardToAddressToParentRegisters.begin();
            iter != m_mapBoardToAddressToParentRegisters.end();
            ++iter )
    {
        boardIDs.push_back( iter->first );
    }

    return boardIDs.size();
}
 
csc::UINT32 RegSimManager::actionRegisterSingle(
    IN bool isRead,
    IN csc::UINT16 boardId,
    IN ChipType chipType,
    IN ChipId chipId,
    IN csc::UINT32 genericAddress,
    IN OUT csc::UINT32& data    
)
{
    if( true == isRead )
    {
        //>>reset data
        data = 0;
        //<<
    }

    bool retValue;
    csc::UINT32 addr = removeBIAddressShift( genericAddress );
    
    if( false == isDpin96BoardId( boardId )  )
    {
        return true;
    }
    else if( addr < m_maxBIAddress )
    {
        if( true == isRead )
        {
            retValue = m_boardToBISpaceMap[ boardId ]->read( 
                                                            addr, 
                                                            &data,
                                                            1 
                                                        );
        }
        else
        {
            retValue = m_boardToBISpaceMap[ boardId ]->write( 
                                                            addr, 
                                                            &data,
                                                            1 
                                                        );
        }

        return retValue;
    }

    if( true == isRead )
    {
        retValue = read(
                        boardId,
                        addr,
                        &data,
                        (csc::UINT32)1,
                        chipType,
                        chipId
                    ); 
    }
    else
    {
        retValue = write(
                        boardId,
                        addr,
                        &data,
                        (csc::UINT32)1,
                        chipType,
                        chipId
                    );   
    }

    return retValue;
}

csc::UINT32 RegSimManager::write(
    IN csc::UINT16 module,
    IN csc::UINT16 slot,
    IN csc::UINT32 addr,
    IN const csc::UINT32* pData,
    csc::UINT32 dataCount,
    IN RegPage page
)
{
#ifdef OLD_DEBUG
    cout << ">>>RegSimManager::write()" << endl;
    cout << "\t" 
            << " module=" << (int)module 
            << " slot=" << (int)slot 
            << " page=0x" << hex << (unsigned int)page << dec
            << " addr=0x" << hex << (unsigned int)addr << dec 
            << " data=0x" << hex << (unsigned int)*pData << dec 
            << " dataCount=" << dataCount
            << endl;
    cout << "<<<RegSimManager::write()" << endl;
#endif

    addr = removeBIAddressShift( addr );

    bool isValid;
    csc::UINT16 boardID;


    isValid = getDpin96BoardID( module, slot, boardID );
    if( false == isValid )
    {
        return true;
    }
    else if( addr < m_maxBIAddress )
    {
        return m_boardToBISpaceMap[ boardID ]->write( 
                                                    addr, 
                                                    pData,
                                                    dataCount 
                                                );
    }

    //>>Check, if the page is not specified, get it from register object, otherwise change/set its value
    //TODO: optimise by using member varable for current page
    csc::UINT32 biPageValue;
    if( RegPage_NONE == page )
    {        
        //readBIPageValue( boardID, biPageValue );
        //page = static_cast<RegPage>(biPageValue);        
        actionBIPage( true, boardID, biPageValue );
        page = static_cast<RegPage>(biPageValue);
    }
    else
    {
        //writeBIPageValue( boardID, page ); 
        biPageValue = page;
        actionBIPage( false, boardID, biPageValue );
    }
    //<<

    //>>Get  ChipType and ChipId values from page
    ChipType chipType;
    ChipId chipId;
    
    GetChipParams( page, chipType, chipId );
    //<<
    
    return write(
                boardID,
                addr,
                pData,
                dataCount,
                chipType,
                chipId
            );    
}

csc::UINT32 RegSimManager::write(
    IN csc::UINT16 boardID,
    IN csc::UINT32 nonPCIAddr,
    IN const csc::UINT32* pData,
    IN csc::UINT32 dataCount,
    IN ChipType chipType,
    IN ChipId chipId
)
{
    if( ChipType_BrodCast == chipType )
    {
        //propogate write action to all CipIds
        chipId = ChipId_BrodCast;

        //>>convert unique, ChipType_OMNI dependent value of the address
        nonPCIAddr = GetUniqueRegAddressByChipType( ChipType_OMNI, nonPCIAddr );
        //<<

        writeSingleChipType(
                    boardID,                    
                    chipId,
                    nonPCIAddr,
                    pData,
                    dataCount
                );

        //>>convert unique, ChipType_IC dependent value of the address
        nonPCIAddr = GetUniqueRegAddressByChipType( ChipType_IC, nonPCIAddr );
        //<<
        writeSingleChipType(
                    boardID,
                    ChipId_IC0,//Exception: there is only one IC0
                    nonPCIAddr,
                    pData,
                    dataCount
                );

        //>>convert unique, ChipType_MC dependent value of the address
        nonPCIAddr = GetUniqueRegAddressByChipType( ChipType_MC, nonPCIAddr );
        //<<
        writeSingleChipType(
                    boardID,
                    chipId,
                    nonPCIAddr,
                    pData,
                    dataCount
                );
    }
    else
    {
        //>>convert unique, chipType dependent value of the address
        nonPCIAddr = GetUniqueRegAddressByChipType( chipType, nonPCIAddr );
        //<<

        if( chipType == ChipType_IC  )
        {
            chipId = ChipId_IC0;//Exception: there is only one IC0
        }

#ifdef OLD_DEBUG
        if( ChipType_OTHER == chipType 
            && ChipId_BrodCast == chipId )
        {
            cout << "ASSERT RegSimManager::write() ChipType_OTHER and ChipId_BrodCast combination. SHould not happen" << endl;
            return 0;
        }
#endif

        return writeSingleChipType(
                    boardID,
                    chipId,
                    nonPCIAddr,
                    pData,
                    dataCount
                );
    }

    return dataCount;
}

csc::UINT32 RegSimManager::read(
    IN csc::UINT16 boardID,
    IN csc::UINT32 nonPCIAddr,
    IN csc::UINT32* pData,
    IN csc::UINT32 dataCount,
    IN ChipType chipType,
    IN ChipId chipId
)
{
    if( ChipType_BrodCast == chipType )
    {
        //propogate read action to all CipIds
        chipId = ChipId_BrodCast;

        //>>convert unique, ChipType_OMNI dependent value of the address
        nonPCIAddr = GetUniqueRegAddressByChipType( ChipType_OMNI, nonPCIAddr );
        //<<

        readSingleChipType(
                    boardID,                    
                    chipId,
                    nonPCIAddr,
                    pData,
                    dataCount
                );

        //>>convert unique, ChipType_IC dependent value of the address
        nonPCIAddr = GetUniqueRegAddressByChipType( ChipType_IC, nonPCIAddr );
        //<<
        readSingleChipType(
                    boardID,
                    ChipId_IC0,//Exception: there is only one IC0
                    nonPCIAddr,
                    pData,
                    dataCount
                );

        //>>convert unique, ChipType_MC dependent value of the address
        nonPCIAddr = GetUniqueRegAddressByChipType( ChipType_MC, nonPCIAddr );
        //<<
        readSingleChipType(
                    boardID,
                    chipId,
                    nonPCIAddr,
                    pData,
                    dataCount
                );
    }
    else
    {
        //>>convert unique, chipType dependent value of the address
        nonPCIAddr = GetUniqueRegAddressByChipType( chipType, nonPCIAddr );
        //<<

        if( chipType == ChipType_IC  )
        {
            chipId = ChipId_IC0;//Exception: there is only one IC0
        }

#ifdef OLD_DEBUG
        if( ChipType_OTHER == chipType 
            && ChipId_BrodCast == chipId )
        {
            cout << "ASSERT RegSimManager::read() ChipType_OTHER and ChipId_BrodCast combination. SHould not happen" << endl;
            return 0;
        }
#endif

        return readSingleChipType(
                    boardID,
                    chipId,
                    nonPCIAddr,
                    pData,
                    dataCount
                );
    }

    return dataCount;
}
csc::UINT32 RegSimManager::read(
    IN csc::UINT16 module,
    IN csc::UINT16 slot,
    IN csc::UINT32 addr,
    IN csc::UINT32* pData,
    csc::UINT32 dataCount,
    IN RegPage page
)
{
#ifdef OLD_DEBUG    
    cout << ">>>RegSimManager::read()" << endl;
    cout << "\t" 
        << " module=" << (unsigned int)module 
        << " slot=" << (unsigned int)slot 
        << " page=0x" << hex << (unsigned int)page << dec
        << " addr=0x" << hex << (unsigned int)addr << dec
        << endl;
    cout << "<<<RegSimManager::read()" << endl;
#endif

    if( 0 == pData
        || 0 == dataCount )
    {
        return 0;
    }

    addr = removeBIAddressShift( addr );

    bool isValid;
    csc::UINT16 boardID;


    isValid = getDpin96BoardID( module, slot, boardID );
    if( false == isValid )
    {
        return true;
    }
    else if( addr < m_maxBIAddress )
    {
        return m_boardToBISpaceMap[ boardID ]->read( 
                                                    addr, 
                                                    pData,
                                                    dataCount 
                                                );
    }    

    //>>Check, if the page is not specified, get it from register object, otherwise change/set its value
    //TODO: optimise by using member varable for current page
    csc::UINT32 biPageValue;
    if( RegPage_NONE == page )
    {        
        //readBIPageValue( boardID, biPageValue );
        //page = static_cast<RegPage>(biPageValue);        
        actionBIPage( true, boardID, biPageValue );
        page = static_cast<RegPage>(biPageValue);
    }
    else
    {
        //writeBIPageValue( boardID, page ); 
        biPageValue = page;
        actionBIPage( false, boardID, biPageValue );
    }
    //<<
    //<<

    //>>Get  ChipType and ChipId values from page
    ChipType chipType;
    ChipId chipId;
    
    GetChipParams( page, chipType, chipId );
    //<<

    //reset read data buffer
    memset( pData, 0, UINT32_SIZE * dataCount );
    //<<

    if( ChipType_BrodCast == chipType )
    {
        //propogate read action to all CipIds
        chipId = ChipId_BrodCast;

        //>>convert unique, ChipType_OMNI dependent value of the address
        addr = GetUniqueRegAddressByChipType( ChipType_OMNI, addr );
        //<<

        readSingleChipType(
                    boardID,                    
                    chipId,
                    addr,
                    pData,
                    dataCount
                );

        //>>convert unique, ChipType_IC dependent value of the address
        addr = GetUniqueRegAddressByChipType( ChipType_IC, addr );
        //<<
        readSingleChipType(
                    boardID,
                    ChipId_IC0,//Exception: there is only one IC0
                    addr,
                    pData,
                    dataCount
                );

        //>>convert unique, ChipType_MC dependent value of the address
        addr = GetUniqueRegAddressByChipType( ChipType_MC, addr );
        //<<
        readSingleChipType(
                    boardID,
                    chipId,
                    addr,
                    pData,
                    dataCount
                );
    }
    else
    {
        //>>convert unique, chipType dependent value of the address
        addr = GetUniqueRegAddressByChipType( chipType, addr );
        //<<

        if( chipType == ChipType_IC  )
        {
            chipId = ChipId_IC0;//Exception: there is only one IC0
        }

        dataCount = readSingleChipType(
                            boardID,
                            chipId,
                            addr,
                            pData,
                            dataCount
                        );
    }

#ifdef OLD_DEBUG    
    cout << "RegSimManager::read()<<< Success. Read "
        << " data=0x" << hex << (unsigned int)(*pData) << dec 
        << " dataCount=" << (unsigned int)dataCount 
        << endl;       
#endif
    
    return dataCount;
}

csc::UINT32 RegSimManager::writeSingleChipType(
    IN csc::UINT16 boardID,
    IN ChipId chipId,
    IN csc::UINT32 addr,
    IN const csc::UINT32* pData,
    IN csc::UINT32 dataCount
)
{  
    if( ChipId_BrodCast == chipId )
    {
        writeSingleChipId(
                boardID,
                ChipId_IC0,
                addr,
                pData,
                dataCount
            );
        
        writeSingleChipId(
                boardID,
                ChipId_IC1,
                addr,
                pData,
                dataCount
            );
    }
    else
    {
        return writeSingleChipId(
                boardID,
                chipId,
                addr,
                pData,
                dataCount
            );
    }

    return dataCount;
}

csc::UINT32 RegSimManager::readSingleChipType(
    IN csc::UINT16 boardID,
    IN ChipId chipId,
    IN csc::UINT32 addr,
    IN csc::UINT32* pData,
    IN csc::UINT32 dataCount
)
{
    if( ChipId_BrodCast == chipId )
    {
        readSingleChipId(
                boardID,
                ChipId_IC0,
                addr,
                pData,
                dataCount
            );
        
        readSingleChipId(
                boardID,
                ChipId_IC1,
                addr,
                pData,
                dataCount
            );
    }
    else
    {
        return readSingleChipId(
                boardID,
                chipId,
                addr,
                pData,
                dataCount
            );
    }

    return dataCount;
}

csc::UINT32 RegSimManager::writeSingleChipId(
    IN csc::UINT16 boardID,
    IN ChipId chipId,
    IN csc::UINT32 addr,
    IN const csc::UINT32* pData,
    IN csc::UINT32 dataCount
)
{
    bool isValid;
    Register* pReg = 0;
    csc::UINT32 regAddrOffset;


    isValid = getRegister(
                        boardID,
                        addr,
                        pReg,
                        regAddrOffset
                    );

    if( false == isValid )
    {
        return 0;
    }
    
#ifdef OLD_DEBUG
    cout << "RegSimManager::writeSingleChipId()" << *pReg << endl;
    //for debugging
#endif
    
    if( true == pReg->isReadOnly() )
    {
        return 0;
    }

    //copy data to local buffer and mask it
    csc::UINT32 localBufferSize = 1024;
    csc::UINT32 localData[localBufferSize];
    csc::UINT32* pLocalData = localData;
    csc::UINT32* pCurSrcData = 0;
    csc::UINT32* pCurDestData = 0;
    bool isAllocced = false;

    if( dataCount > localBufferSize )
    {
        pLocalData = new csc::UINT32[dataCount];
        isAllocced = true;
    }

    /*
    Data masking is not correct to do here, because the getRegister does not work for intersecting registers;
    Masking is done in service layer, thus it should be skipped here.
    In tests, data masking should be done before calling write operation by using the getRegisterMask()
    
    //csc::UINT32 regMask = pReg->getMask();
    */
    //copy all data into pLocalData, remove write-enable-bits and mask it
    pCurSrcData = pLocalData;
    for(    csc::UINT32 i = 0;
            i < dataCount;
            ++i, ++pCurSrcData, ++pData
        )
    {
        //copy
        *pCurSrcData = *pData;

        //remove write-enable-bits
        pReg->removeWriteEnablingBits( *pCurSrcData );

        //mask data with register bitmask
        //*pCurSrcData &= regMask;  //commented out, see maksing comments above
    }

    bool isChannelReg = pReg->isChannelRegister();
    std::vector<short> channelList;

    if( true == isChannelReg )
    {
        if( false == getQualChannelList( boardID, pReg->getChipType(), chipId, channelList ) )
        {
            if( true == isAllocced )
            {
                delete[] pLocalData;
            }
            //no qulified channel
            return 0;
        }
    }

    short currentChannel;
    std::vector<short>::iterator channelIter;

    channelIter = channelList.begin();
    currentChannel = ( true == isChannelReg ? *channelIter : INVALID_CHANNEL_NUMBER );

    csc::UINT32* pMemoryData = 0;
    csc::UINT32 freeDataCount;
    while( true )
    {
        isValid = pReg->getDataByChipId(
                            chipId,
                            regAddrOffset,
                            currentChannel,
                            pMemoryData,
                            freeDataCount //not used
                        );
        if( false == isValid )
        {
            break;
        }

#ifdef OLD_DEBUG
        if( dataCount > freeDataCount )
        {
            cout << "ASSERT: RegSimManager::writeSingleChipId() dataCount= "<< (unsigned int)dataCount << " >  freeDataCount=" << (unsigned int)freeDataCount << endl;
            dataCount = freeDataCount;
        }
#endif

        //
        pCurSrcData = pLocalData;
        pCurDestData = pMemoryData;
        for(    csc::UINT32 i = 0;
                i < dataCount;
                ++i, ++pCurSrcData, ++pCurDestData
        )
        {
            //write data into memory
            *pCurDestData = *pCurSrcData;
        }

        //>>Propagate wirte action
        PropagationArguments args;

        args.m_boardID = boardID;
        args.m_chipId = chipId;
        args.m_pData = pMemoryData;//use pMemoryData pointer because the pData is not valid
        args.m_dataCount = dataCount;
        /*TODO: move action propagation to Attribute class, e.g. pReg->getAttribute().propagate( &args ); 
        this will exclute search during runtime, instead increase initialization time
        */
        m_actPropMgr.propagate( GetGenericPCIRegAddress( addr ), &args );
        //<<

        if( INVALID_CHANNEL_NUMBER == currentChannel )
        {
            break;
        }
        else
        {
            ++channelIter;
            if( channelList.end() == channelIter )
            {
                break;
            }

            currentChannel = *channelIter;
        }
    }

    if( true == isAllocced )
    {
        delete[] pLocalData;
    }

    return dataCount;
}

csc::UINT32 RegSimManager::readSingleChipId(
    IN csc::UINT16 boardID,
    IN ChipId chipId,
    IN csc::UINT32 addr,
    IN csc::UINT32* pData,
    IN csc::UINT32 dataCount
)
{
    bool isValid;
    Register* pReg = 0;
    csc::UINT32 regAddrOffset;

    isValid = getRegister(
                        boardID,
                        addr,
                        pReg,
                        regAddrOffset
                    );
    if( false == isValid )
    {
        return false;
    }
       
#ifdef OLD_DEBUG
    cout << "RegSimManager::readSingleChipId()" << static_cast<const Register&>(*pReg) << endl;
#endif

    if( true == pReg->isWriteOnly() )
    {
        return 0;
    }


    bool isChannelReg = pReg->isChannelRegister();
    std::vector<short> channelList;

    if( true == isChannelReg )
    {
        if( false == getQualChannelList( boardID, pReg->getChipType(), chipId, channelList ) )
        {
            //no qulified channel
            return 0;
        }
    }


    short currentChannel;
    std::vector<short>::iterator channelIter;

    channelIter = channelList.begin();
    currentChannel = ( true == isChannelReg ? *channelIter : INVALID_CHANNEL_NUMBER );

    csc::UINT32* pCurSrcData = 0;
    csc::UINT32* pMemoryData = 0;
    csc::UINT32 freeDataCount;
    while( true )
    {
        isValid = pReg->getDataByChipId(
                            chipId,
                            regAddrOffset,
                            currentChannel,
                            pMemoryData,
                            freeDataCount //not used
                        );

        if( false == isValid )
        {
            return 0;
        }
        
#ifdef OLD_DEBUG
        if( dataCount > freeDataCount )
        {
            cout << "ASSERT: RegSimManager::readSingleChipId() dataCount= "<< (unsigned int)dataCount << " >  freeDataCount=" << (unsigned int)freeDataCount << endl;
            //get minimium of dataCount and freeDataCount
            dataCount = freeDataCount;
        }
#endif

        //
        pCurSrcData = pMemoryData;
        for(    csc::UINT32 i = 0, *pt = pData;
                i < dataCount;
                ++i, ++pCurSrcData, ++pt//shift input buffer start after every read
        )
        {
            //OR all memory data with buffer content
            *pt |= *pCurSrcData;
        }

        if( INVALID_CHANNEL_NUMBER == currentChannel )
        {
            break;
        }
        else
        {
            ++channelIter;
            if( channelList.end() == channelIter )
            {
                break;
            }

            currentChannel = *channelIter;
        }
    }

    return dataCount;
}
/**********************************************************************/
//>>RegSimManager utility methods
//<<RegSimManager utility methods
/**********************************************************************/


/**********************************************************************/
//>>RegSimManager DEBUG methods
#ifdef OLD_DEBUG

void RegSimManager::initSectionStringMap()
{
    if( 0 != m_sectionStrings.size() )
    {
        return;
    }

    m_sectionStrings[OMNI] = "OMNI";
    m_sectionStrings[EMU] = "EMU";
    m_sectionStrings[MCFPGA] = "MCFPGA";
    m_sectionStrings[ANC] = "ANC";
    m_sectionStrings[IC] = "IC";
    m_sectionStrings[BIF] = "BIF";
    m_sectionStrings[BI] = "BI";
    m_sectionStrings[ASICS] = "ASICS";
}

const char* RegSimManager::getSectionString(
    csc::UINT16 section
)
{
    return m_sectionStrings.find( section )->second;
}



void RegSimManager::generateReadBackScriptForBringup()
{
    cout << "RegSimManager::generateReadBackScriptForBringup()>>>"<< endl;

    WriteEnableBitData* pWriteEnableBitData;
    csc::UINT16 i;
    csc::UINT16 mapSize = getSizeofWriteEnableBitMap();
        
    for(    i = 0, pWriteEnableBitData = &writeEnableBitMap[0];
            i < mapSize;
            ++i, ++pWriteEnableBitData
        )
    {
        RegAttribute* pAttrib = 0;
        if( false == findAttribute( pWriteEnableBitData->m_address, pAttrib ) )
        {
            continue;
        }

        if( DEFAULT_DATA_COUNT < pAttrib->getDescExt().size )
        {
            cout << "ASSERT: WriteEnableBit in a non-singleword register: name=" << pAttrib->getDescExt().name 
                << " address=0x" << hex << (unsigned int)pAttrib->getDescExt().address << endl;
            continue;
        }
        /*
        if( 1 == pAttrib->getDescExt().w_only )
        {
            cout << "ASSERT: WriteEnableBit in a non-singleword register: name=" << pAttrib->getDescExt().name 
                << " address=0x" << hex << pAttrib->getDescExt().address << endl;
        }
        */
        if(1 == pAttrib->getDescExt().r_only )
        {
            cout << "ASSERT: WriteEnableBit in the ReadOnly register: name=" << pAttrib->getDescExt().name 
                << " address=0x" << hex << (unsigned int)pAttrib->getDescExt().address << endl;
            continue;
        }
        
        csc::UINT32 data = 0x1;
        //Set to 1 only the enableBit
        data <<= pWriteEnableBitData->m_enableBitNumber;

        std::string readCmd("read ");
        readCmd += getSectionString( pAttrib->getDescExt().section );

        if( OMNI == pAttrib->getDescExt().section 
            || MCFPGA == pAttrib->getDescExt().section )
        {
            readCmd += "0";
        }

        readCmd = readCmd + ":" + pAttrib->getDescExt().name + " = 0x0";
        
        if( 1 != pAttrib->getDescExt().bitfield )
        {
             readCmd += " mask=0xFFFFFFFF";
        }
         
        if( 1 == pAttrib->getDescExt().chnl )
        {
            readCmd += " vpins=0";
        }

        std::string writeCmd("write ");
        writeCmd += getSectionString( pAttrib->getDescExt().section );

        if( OMNI == pAttrib->getDescExt().section 
            || MCFPGA == pAttrib->getDescExt().section )
        {
            writeCmd += "0";
        }
       
        writeCmd = writeCmd + ":" + pAttrib->getDescExt().name;
        
        char buf[1024];
        int bufOffset = 0;
        bufOffset += sprintf( &buf[bufOffset], "=0x%x", (unsigned int)data );
        
        if( 1 != pAttrib->getDescExt().bitfield )
        {
            bufOffset += sprintf( &buf[bufOffset], " mask=0xFFFFFFFF");
        }
         
        if( 1 == pAttrib->getDescExt().chnl )
        {
            bufOffset += sprintf( &buf[bufOffset], " vpins=0");
        }
        buf[bufOffset] = 0;
        

        cout << readCmd << endl;
        cout << writeCmd << endl;
        cout << readCmd << endl;
        cout << endl;
    }

    cout << "RegSimManager::generateReadBackScriptForBringup()<<<"<< endl;
}

void RegSimManager::printRegisterStatistics()
{
    std::vector< RegAttribute* >::const_iterator iter;

    cout << "Channel && burst registers:"<< endl;
    for(    iter = m_attrubutes.begin();
            iter != m_attrubutes.end();
            ++iter )
    {
        const RegisterDescExt& descExt = (*iter)->getDescExt();
    
        
        if( 1 == descExt.chnl && descExt.size > 1 )
        {
            cout << "\t" << "address=0x"<< hex << (unsigned int)descExt.address << dec << " name=" << descExt.name << " size=" << (unsigned int)descExt.size 
                <<" doublePaging=" << (descExt.isSupportDoublePaging() ? "TRUE":"FALSE") << endl;
        }        
    }
    
    printCrossRegisterStatistics();
    printChannelRegisterStatistics();
    
    
    cout << "OMNI+IC+MCFPGA(ChipTypes 0,1,2) memory size per board=0x" << hex << (unsigned int)RegSimManager::m_total32BitDataCount << dec << endl;
    csc::UINT32 sz = 4 * 0x8000;
    cout << "BI space(ChipTypes 3,4,5,6) is 4 * 0x8000 =0x" << hex << (unsigned int)sz << dec << endl;
    sz = RegSimManager::m_total32BitDataCount + 4 * 0x8000;
    cout << "Total 32bit data count per board=0x" << hex << (unsigned int)sz << dec << endl;
    sz *= 4;
    cout << "Total byte count per board=0x" << hex << (unsigned int)sz << dec << "(decimal:"<< (unsigned int)sz << ")" << endl;
    throw "";
}

bool RegSimManager::findRegister( csc::UINT32 rt_chipType, csc::UINT32 address, RegisterDesc*& pLastFound )
{
    RegisterDesc* pCur = 0;

    if( 0 == pLastFound )
    {
        pCur = &datamap[0];
    }
    else
    {
        pCur = pLastFound + 1;
    }

    for(    ; 
            pCur < &datamap[NUM_RtAddress]; 
            ++pCur
    )
    {
        if( pCur->address == address && rt_chipType == pCur->section )
        {
            pLastFound = pCur;
            return true;
        }
    }

    return false;
}

void RegSimManager::printChannelRegisterStatistics()
{
    csc::UINT32 omniChannelRegisterCount = 0;
    csc::UINT32 totalChannelRegisterCount = 0;
    
    for(    RegisterDesc* pCur = &datamap[0];
            pCur < &datamap[NUM_RtAddress]; 
            ++pCur
    )
    {
        //process only BY registers
        if( 0 == pCur->address )
        {
            continue;
        }
        
        if( 1 != pCur->chnl )
        {
            continue;
        }
        
        if( OMNI == pCur->section )
        {
            ++omniChannelRegisterCount;
        }
        
        ++totalChannelRegisterCount;      
    }
    
    cout << ">>> printChannelRegisterStatistics " << endl;
    cout << "OMNI channelRegisterCount= " << omniChannelRegisterCount << endl;
    cout << "Total channelRegisterCount= " << totalChannelRegisterCount << endl;
    cout << "<<< printChannelRegisterStatistics " << endl;
}        

void RegSimManager::printCrossRegisterStatistics()
{
    RegisterDesc* pCur;
    for(    RegisterDesc* pCur = &datamap[0];
            pCur < &datamap[NUM_RtAddress]; 
            ++pCur
    )
    {
        //process only BY registers
        if( BI != pCur->section )
        {
            continue;
        }

        int icIntersectionCount = 0;
        //cout << "BI & IC address intersections: addr=0x" << hex << pCur->address << " BIname=" << pCur->name << endl;
        RegisterDesc* pCurIC = 0;
        while( true == findRegister(ASICS, pCur->address, pCurIC ) )
        {
            cout << "\t" << "ICname=" <<  pCurIC->name << endl;
            ++icIntersectionCount;
        }
        if( 0 == icIntersectionCount )
        {
            cout << "\t" << "NONE" << endl;
        }

        int asicsIntersectionCount = 0;
        cout << "BI & ASICS address intersections: addr=0x" << hex << (unsigned int)pCur->address << " BIname=" << pCur->name << endl;
        RegisterDesc* pCurAsics = 0;
        while( true == findRegister(ASICS, pCur->address, pCurAsics ) )
        {
            cout << "\t" << "ASICSname=" <<  pCurAsics->name << endl;
            ++asicsIntersectionCount;
        }
        if( 0 == asicsIntersectionCount )
        {
            cout << "\t" << "NONE" << endl;
        }

        if( 0 !=icIntersectionCount 
            || 0 != asicsIntersectionCount )
        {
            cout << "BI address IS NOT UNIQUE: addr=0x" << hex <<(unsigned int) pCur->address << " BIname=" << pCur->name << endl;
        }
    }
    
    cout << ">>> Memory statistics " << endl;
    csc::UINT32 biSpace = 0;
    csc::UINT32 icSpace = 0;
    csc::UINT32 asicsSpace = 0;
    csc::UINT32 omniSpace = 0;
    csc::UINT32 mcfpgaSpace = 0;
        
    {
        csc::UINT32 minBiAddress;
        csc::UINT32 maxBiAddress;         
        bool isInited = false;
        for(   pCur = &datamap[0];
                pCur < &datamap[NUM_RtAddress]; 
                ++pCur
        )
        {
            //process only BY registers
            if( BI != pCur->section || 0 == pCur->address )
            {
                continue;
            }
            
            if( false == isInited )
            {
                minBiAddress = pCur->address;
                maxBiAddress = pCur->address;
                isInited = true;
            }
            else
            {
                if( minBiAddress > pCur->address )
                {
                    minBiAddress = pCur->address;            
                }
                if( maxBiAddress < pCur->address )
                {
                    maxBiAddress = pCur->address;
                }
            }
            
            csc::UINT32 size = pCur->size;
            if( true == 0x1 & pCur->chnl )
            {
                size *= 96;
            }
            
            biSpace += size;
        } 
    
        cout << "BI"
            << " minBiAddress=0x" << hex << minBiAddress << dec
            << " maxBiAddress=0x" << hex << maxBiAddress << dec
            << " biSpace=0x" << hex << biSpace << dec
            << endl
            << endl;
    }
        
    {
        csc::UINT32 minICAddress = datamap[0].address;
        csc::UINT32 maxICAddress = datamap[0].address;       
        bool isInited = false;
        for(   pCur = &datamap[0];
                pCur < &datamap[NUM_RtAddress]; 
                ++pCur
        )
        {
            //process only BY registers
            if( IC != pCur->section || 0 == pCur->address )
            {
                continue;
            }
            
            if( false == isInited )
            {
                minICAddress = pCur->address;
                maxICAddress = pCur->address;
                isInited = true;
            }
            else
            {
                if( minICAddress > pCur->address )
                {
                    minICAddress = pCur->address;            
                }
                if( maxICAddress < pCur->address )
                {
                    maxICAddress = pCur->address;
                }
            }
            
            csc::UINT32 size = pCur->size;
            if( true == 0x1 & pCur->chnl )
            {
                size *= 96;
            }
            
            icSpace += size;
        }    
        cout << "IC"
            << " minICAddress=0x" << hex << minICAddress << dec
            << " maxICAddress=0x" << hex << maxICAddress << dec
            << " icSpace=0x" << hex << icSpace << dec
            << endl
            << endl;   
    }
        
    {
        csc::UINT32 minASICSAddress = datamap[0].address;
        csc::UINT32 maxASICSAddress = datamap[0].address;        
        bool isInited = false;
        for(   pCur = &datamap[0];
                pCur < &datamap[NUM_RtAddress]; 
                ++pCur
        )
        {
            //process only BY registers
            if( ASICS != pCur->section || 0 == pCur->address )
            {
                continue;
            }
            
            if( false == isInited )
            {
                minASICSAddress = pCur->address;
                maxASICSAddress = pCur->address;
                isInited = true;
            }
            else
            {            
                if( minASICSAddress > pCur->address )
                {
                    minASICSAddress = pCur->address;            
                }
                if( maxASICSAddress < pCur->address )
                {
                    maxASICSAddress = pCur->address;
                }
            }
            
            csc::UINT32 size = pCur->size;
            if( true == 0x1 & pCur->chnl )
            {
                size *= 96;
            }
            
            asicsSpace += size;
        }    
        cout << "ASICS"
            << " minASICSAddress=0x" << hex << minASICSAddress << dec
            << " maxASICSAddress=0x" << hex << maxASICSAddress << dec
            << " asicsSpace=0x" << hex << asicsSpace << dec
            << endl
            << endl;    
    }
    
   {
        csc::UINT32 minOMNIAddress = datamap[0].address;
        csc::UINT32 maxOMNIAddress = datamap[0].address;
        bool isInited = false;
        for(   pCur = &datamap[0];
                pCur < &datamap[NUM_RtAddress]; 
                ++pCur
        )
        {
            //process only BY registers
            if( OMNI != pCur->section || 0 == pCur->address )
            {
                continue;
            }
            
            if( false == isInited )
            {
                minOMNIAddress = pCur->address;
                maxOMNIAddress = pCur->address;
                isInited = true;
            }
            else
            {
                if( minOMNIAddress > pCur->address )
                {
                    minOMNIAddress = pCur->address;            
                }
                if( maxOMNIAddress < pCur->address )
                {
                    maxOMNIAddress = pCur->address;
                }
            }
            
            csc::UINT32 size = pCur->size;
            size *= 2;
            if( true == 0x1 & pCur->chnl )
            {
                size *= 96;
            }
            
            omniSpace += size;
        }    
        cout << "OMNI"
            << " minOMNIAddress=0x" << hex << minOMNIAddress << dec
            << " maxOMNIAddress=0x" << hex << maxOMNIAddress << dec
            << " omniSpace=0x" << hex << omniSpace << dec
            << endl
            << endl;    
    }    
    
   {
        csc::UINT32 minMCFPGAAddress = datamap[0].address;
        csc::UINT32 maxMCFPGAAddress = datamap[0].address;        
        bool isInited = false;
        for(   pCur = &datamap[0];
                pCur < &datamap[NUM_RtAddress]; 
                ++pCur
        )
        {
            //process only BY registers
            if( MCFPGA != pCur->section || 0 == pCur->address )
            {
                continue;
            }
            
            if( false == isInited )
            {
                minMCFPGAAddress = pCur->address;
                maxMCFPGAAddress = pCur->address;
                isInited = true;
            }
            else
            {
                if( minMCFPGAAddress > pCur->address )
                {
                    minMCFPGAAddress = pCur->address;            
                }
                if( maxMCFPGAAddress < pCur->address )
                {
                    maxMCFPGAAddress = pCur->address;
                }
            }
            
            csc::UINT32 size = pCur->size;
            size *= 2;
            if( true == 0x1 & pCur->chnl )
            {
                size *= 96;
            }
            
            mcfpgaSpace += size;
        }    
        cout << "MCFPGA"
            << " minMCFPGAAddress=0x" << hex << minMCFPGAAddress << dec
            << " maxMCFPGAAddress=0x" << hex << maxMCFPGAAddress << dec
            << " mcfpgaSpace=0x" << hex << mcfpgaSpace << dec
            << endl
            << endl;    
    }    

    csc::UINT32 total_32Bit_dataCount = biSpace + icSpace  + asicsSpace + omniSpace + mcfpgaSpace;
    csc::UINT32 total_byte_dataCount = total_32Bit_dataCount * 4;
    
    cout << "total_32Bit_dataCount=0x"<< hex << total_32Bit_dataCount << dec << " (decimal:" << total_32Bit_dataCount << endl;
    cout << "total_byte_dataCount=0x"<< hex << total_byte_dataCount << dec << " (decimal:" << total_byte_dataCount << endl;
    
    cout << endl << "<<< Memory statistics " << endl;
    
}
#endif
//<<RegSimManager DEBUG methods
/**********************************************************************/

void RegSimManager::actionChReg(
    IN bool isRead
    , IN csc::UINT16 boardID
    , IN ChipType chipType
    , IN ChipId chipId 
    , IN OUT csc::UINT32& regValue
)
{
    csc::BYTE section;
    csc::UINT32 addr;
    //RegPage page;
           
    switch( chipType )
    {
    case ChipType_OMNI:
        {
            if( ChipId_IC0 != chipId 
                && ChipId_IC1 != chipId 
            )
            {
                cout << "RegSimManager::actionChReg() invalid chipId=" << (unsigned int)chipId << endl;
                throw (-1);
            }
                    
            section = OMNI; 
            addr = A_OM_CH_REG;                        
            //page = ( ChipId_IC0 == chipId ? Page_Omni_0 : Page_Omni_1 );
        }
        break;
    case ChipType_IC:
        {
            section = IC; 
            addr = A_IC_CH_REG;
            //page = Page_IC_0;        
        }
        break;
    default:   
        cout << "RegSimManager::actionChReg() invalid chipType=" << (unsigned int)chipType << endl;
        throw (-1);
    }
    
    csc::UINT32 chRegAddress;
    Register* pReg = 0;
    csc::UINT32* pData = 0;
    csc::UINT32 regOffset;
        
    chRegAddress = GetUniqueRegAddress( 
            section
            , RegSimManager::removeBIAddressShift( addr ) 
        );
    
    getRegister(
                    boardID,
                    chRegAddress,
                    pReg,
                    regOffset
                );
                
#ifdef OLD_DEBUG
    if( false == isValid 
        || 0 == pReg
        || 0 != regOffset )
    {
        cout << "ASSERT: IC_CH_REG register is not found for"
            <<" address=0x" << hex << (unsigned int)chRegAddress << dec 
            << endl;
        return;
    }
#endif//#ifdef DEBUG

    pReg->getDataByChipId(
                chipId
                , 0 //offset inside register, is 0 for DEFAULT_DATA_COUNT regs
                , INVALID_CHANNEL_NUMBER
                , pData //OUT
                , regOffset//OUT not used
            );  

    //read data from memory pointed by pData
    if( isRead )
    {
        regValue = *pData;
    }
    else
    {
        *pData = regValue;
    }
  
#ifdef OLD_DEBUG  
    cout << "RegSimManager::actionIcChReg()"
        << " action=" << (isRead ? "READ":"WRITE") 
        << " data=0x" << hex << (unsigned int)(*pData) << dec
        << endl;
#endif        
}

/*
The function returns  fully qualifyed channel-list. 
To accomplish this, it
	a) get active channel list
	b) from IC_SITE_ID memory-register, get referred sites of active channels
	c) remove from active channel list all those items which have sites which are not active in IC_SITE_QUAL memory-register
*/
bool RegSimManager::getQualChannelList(
   IN csc::UINT16 boardID
   , IN ChipType chipType
   , IN ChipId chipId
   , OUT std::vector<short>& qualFullyQualChannelList
)
{
    //>>read data from memory pointed by pData
    csc::UINT32 chRegValue;
    
    actionChReg( 
            true
            , boardID
            , chipType
            , chipId
            , chRegValue 
        );
    //<<

    //>>get active channel list
    std::vector<short> qualChannelList;
    getQualSignals( chRegValue
        , boardID
        , chipType
        , chipId
        , qualChannelList 
    );

    if( 0 == qualChannelList.size() )
    {
        return false;
    }
    //<<
    csc::UINT32 addr;
    Register* pReg = 0;
	//the SiteIdData will have 96 entries, each will correspond to a channel on the board 
	//and will show to which site the current channel is bind to
    csc::UINT32* pSiteIdData = 0;
	//The SiteQualData will have 8 entries, each entry will indicate site qualification info
	//1st: sites 0-31, 2nd: sites 32-63, ..., 8th: sites 224-255
    csc::UINT32* pSiteQualData = 0;
    csc::UINT32 regOffset;

    //>>get IC_SITE_ID register
    addr = GetUniqueRegAddress( (csc::BYTE)IC, RegSimManager::removeBIAddressShift( A_IC_SITE_ID ) );
    getRegister(
        boardID,
        addr,
        pReg,
        regOffset
    );

    pReg->getDataByChipId(
                chipId
                , 0 //offset inside register, is 0 for DEFAULT_DATA_COUNT regs
                , INVALID_CHANNEL_NUMBER
                , pSiteIdData //OUT
                , regOffset//OUT not used
            );
    //<<get IC_SITE_ID register

    //>>get IC_SITE_QUAL register
    addr = GetUniqueRegAddress( (csc::BYTE)IC, RegSimManager::removeBIAddressShift( A_IC_SITE_QUAL ) );
    getRegister(
        boardID,
        addr,
        pReg,
        regOffset
    );

    pReg->getDataByChipId(
        chipId
        , 0 //offset inside register, is 0 for DEFAULT_DATA_COUNT regs
        , INVALID_CHANNEL_NUMBER
        , pSiteQualData //OUT
        , regOffset//OUT not used
        , 1
    );
    //<<get IC_SITE_QUAL register

    std::vector<short>::const_iterator iterChan;
    unsigned int siteQualMemoryEntry;
    unsigned int currentSiteId;
    unsigned int currentSiteQualOffset;
    unsigned int currentSiteBit;

    for( iterChan = qualChannelList.begin();
         iterChan != qualChannelList.end();
         ++iterChan )
    {
        siteQualMemoryEntry = *( pSiteIdData+(*iterChan) );

#ifdef OLD_DEBUG
        std::cerr << "siteQualMemory[ " << *iterChan << " ] = 0x" << std::hex << siteQualMemoryEntry << std::dec << std::endl;
#endif //#ifdef OLD_DEBUG

        /*From Sierra: 
		"None" bit -
		1) used to specify that this channel is not associated with any site

        2) immediately and unconditionally site qualifies the channel and 
        is not subject to the above re-calculation stipulation  

		HH: these two condition contradicts to each other!
        */
        if( 0x100 & siteQualMemoryEntry )
        {
#ifdef OLD_DEBUG
            std::cerr << "\"none\" is set for siteQualMemory[ " << *iterChan << " ] = 0x" << std::hex << siteQualMemoryEntry << std::dec << std::endl;
            std::cerr << "thus the channel=" << *iterChan << " is qualified for all sites." << std::endl;
#endif //#ifdef OLD_DEBUG
            //the current channel qualified for all sites: HH, TODO: is this correct?
            qualFullyQualChannelList.push_back( *iterChan );
            continue;
        }
        else
        {
            currentSiteId = siteQualMemoryEntry & 0xFF;//get last 8 bits(this is extra)
        }

		//The currentSiteQualOffset value will be the offset in pSiteQualData buffer: 
		// values from 0-31 means to look at 1st word, 
		// values from 32-63: 2nd word
		// ... values from 224-255: 8th word
        currentSiteQualOffset = currentSiteId / 32;

		//The currentSiteBit will be the bit inside the current SiteQualData entry
		//If it is on, the current site is qualified.
        currentSiteBit = ( 1 << ( currentSiteId % 32 ) );


#ifdef OLD_DEBUG
        std::cerr << "The SiteId=" << currentSiteId << " is " << ( false == ( *( pSiteQualData + currentSiteQualOffset ) & currentSiteBit ) ? "NOT": "")<< " qualified." << std::endl;
		std::cerr << "\t SiteId=" << currentSiteId << " offset=" << currentSiteQualOffset << " siteBit=0x" << hex << currentSiteBit << " data= 0x" << *( pSiteQualData + currentSiteQualOffset ) << dec << std::endl;

#endif //#ifdef OLD_DEBUG

        if( *( pSiteQualData + currentSiteQualOffset ) & currentSiteBit )
        {
            //if the current site-bit is set, then the site is quilifyed and the current channel is fully qualified
            //otherwise the current channel is not fully-qualified; thus not included into out channel-list;
            qualFullyQualChannelList.push_back( *iterChan );

#ifdef OLD_DEBUG
            std::cerr << "The current channel=" << *iterChan << " is site qualified." << std::endl;
#endif //#ifdef OLD_DEBUG
        }
#ifdef OLD_DEBUG
        else
        {
            std::cerr << "The current channel=" << *iterChan << " IS NOT site qualified." << std::endl;
        }
#endif //#ifdef OLD_DEBUG
    }

    return ( 0 != qualFullyQualChannelList.size() );
}

void RegSimManager::getQualSignals(
    IN csc::UINT32 chRegValue
    , IN csc::UINT16 boardID 
    , IN ChipType chipType
    , IN ChipId chipId    
    , OUT std::vector<short>& qualSignalList
)
{   
    csc::UINT32 data;
    short ramFirstChannel;
    csc::UINT32 ramAddr;
    csc::UINT32 ramOffset = RegSimManager::addBIAddressShift( chRegValue );

    //>>empty old data
    qualSignalList.clear();
    //<<
    
    if( ChipType_IC == chipType )
    {
        //>>Get channels from IC_VP_MAP_RAM
       ramAddr = A_IC_VP_MAP_RAM;
       ramAddr += ramOffset;
        if( false == RegSimManager::actionRegisterSingle(
                        true, //IN bool isRead,
                        boardID,
                        ChipType_IC,
                        ChipId_IC0,
                        ramAddr,
                        data    
                    )
        )                
        {
            return;
        }
        
        ramFirstChannel = 0;
        addQualSignalToList( data, ramFirstChannel, qualSignalList );
        //<<Get channels from IC_VP_MAP_RAM
        
        
        //>>Get channels from IC_VP_MAP_RAM1
       ramAddr = A_IC_VP_MAP_RAM1;
       ramAddr += ramOffset;
        if( false == RegSimManager::actionRegisterSingle(
                            true, //IN bool isRead,
                            boardID,
                            ChipType_IC,
                            ChipId_IC0,
                            ramAddr,
                            data    
                        )
        )                    
        {
            return;
        }
                
        ramFirstChannel += 24;
        addQualSignalToList( data, ramFirstChannel, qualSignalList );
        //<<Get channels from IC_VP_MAP_RAM1                 
        
        //>>Get channels from IC_VP_MAP_RAM2
       ramAddr = A_IC_VP_MAP_RAM2;
       ramAddr += ramOffset;
       if( false == RegSimManager::actionRegisterSingle(
                            true, //IN bool isRead,
                            boardID,
                            ChipType_IC,
                            ChipId_IC0,
                            ramAddr,
                            data    
                        )
        )                    
        {
            return;
        }
        
        ramFirstChannel += 24;
        addQualSignalToList( data, ramFirstChannel, qualSignalList );
        //<<Get channels from IC_VP_MAP_RAM2  
        
        //>>Get channels from IC_VP_MAP_RAM3
        ramAddr = A_IC_VP_MAP_RAM3;
        ramAddr += ramOffset;
        if( false == RegSimManager::actionRegisterSingle(
                            true, //IN bool isRead,
                            boardID,
                            ChipType_IC,
                            ChipId_IC0,
                            ramAddr,
                            data    
                        )
        )
        {
            return;
        } 
        
        ramFirstChannel += 24;
        addQualSignalToList( data, ramFirstChannel, qualSignalList );
        //<<Get channels from IC_VP_MAP_RAM3 
    }
    else if( ChipType_OMNI == chipType )
    {
        //>>Get channels from OM_VP_RAMs
        ramAddr = A_OM_VP_RAM0;
        ramAddr += ramOffset;
        if( false == RegSimManager::actionRegisterSingle(
                            true //IN bool isRead,
                            , boardID
                            , ChipType_OMNI
                            , chipId
                            , ramAddr
                            , data    
                        )
        )                
        {
            return;
        }
        
        ramFirstChannel = 0;
        addQualSignalToList( data, ramFirstChannel, qualSignalList );
        
        ramAddr = A_OM_VP_RAM1;
        ramAddr += ramOffset;
        if( false == RegSimManager::actionRegisterSingle(
                        true //IN bool isRead,
                        , boardID
                        , ChipType_OMNI
                        , chipId
                        , ramAddr
                        , data    
                    )
        )                
        {
            return;
        }
        
        ramFirstChannel += 24;
        addQualSignalToList( data, ramFirstChannel, qualSignalList );        
        //<<Get channels from OM_VP_RAMs    
    }
}

void RegSimManager::addQualSignalToList(
    IN csc::UINT32 signalsBitList,
    IN csc::UINT16 firstChannel, 
    OUT std::vector<short>& qualSignalList
)
{
    csc::UINT32 i;
    csc::UINT32 bit;
    
    for(    i = 0, bit = 1;
            i < 24;
            ++i, bit <<= 1
    )
    {
        if( signalsBitList & bit )
        {
            qualSignalList.push_back( i + firstChannel );
        }        
    }
}
/* DO NOT REMOVE: review in the future!
void RegSimManager::getQualChannels(
    IN csc::UINT16 boardID, 
    IN std::vector<short>& qualSignalList,
    OUT std::vector<short>& qualChannelList
)
{
    csc::UINT32 regAddr;
    Register* pReg = 0;
    csc::UINT32* pSiteIdData = 0;
    csc::UINT32 siteIdDataCount;
 

    //>>Get SITE_ID data for 96 channels
    regAddr = GetUniqueRegAddress( (csc::BYTE)IC, RegSimManager::removeBIAddressShift( A_IC_SITE_ID ) );
    pReg = m_mapBoardToAddressToParentRegisters[ boardID ][ regAddr ];
    
#ifdef OLD_DEBUG
    if( 0 == pReg )
    {
        cout << "ASSERT: IC_SITE_ID register is not found  for address=0x" << hex << (unsigned int)regAddr << dec  << endl;
        return;
    }
    
    cout << "IC_SITE_ID:" << *pReg << endl;
#endif    

    pReg->getDataByChipId(
                ChipId_IC0,//This is exception: IC_SITE_ID has only ChipId_IC0: TODO, review
                0,
                INVALID_CHANNEL_NUMBER,
                pSiteIdData,//OUT
                siteIdDataCount//OUT
            );
            
#ifdef OLD_DEBUG
    if( 96 != siteIdDataCount )
    {
        cout << "ASSERT: IC_SITE_ID register contains less data than 96: siteIdDataCount=" << (unsigned int)siteIdDataCount << endl;
        return;
    }    
#endif
    //<<Get SITE_ID data for 96 channels

     
    csc::UINT32* pSiteQualData;
    csc::UINT32 siteQualDataCount;   
    
    //>>Get IC_SITE_QUAL data for 96 channels
    regAddr = GetUniqueRegAddress( (csc::BYTE)IC, RegSimManager::removeBIAddressShift( A_IC_SITE_QUAL ) );
    pReg = m_mapBoardToAddressToParentRegisters[ boardID ][ regAddr ];
    
#ifdef OLD_DEBUG
    cout << "IC_SITE_QUAL address=0x" << hex << (unsigned int)regAddr << dec << endl;
    if( 0 == pReg )
    {
        cout << "ASSERT: IC_SITE_QUAL register is not found" << endl;
        return;
    }
    
    cout << "IC_SITE_QUAL:" << *pReg << endl;
#endif    

    pReg->getDataByChipId(
                ChipId_IC0,//This is exception: IC_SITE_QUAL has only ChipId_IC0: TODO, review
                0,
                INVALID_CHANNEL_NUMBER,
                pSiteQualData,//OUT
                siteQualDataCount//OUT
            );
            
#ifdef OLD_DEBUG
    if( 8 != siteQualDataCount )
    {
        cout << "ASSERT: IC_SITE_QUAL register contains less data than 8: siteQualDataCount=" << (unsigned int)siteQualDataCount << endl;
        return;
    }    
#endif
    //<<Get IC_SITE_QUAL data for 96 channels
    
    //pSiteIdData contains 96 values of signal to site map values for each of signals
    csc::UINT32 noSiteIdBitValue = 0x100;
    for(    short signalId = 0;
            signalId < (short)siteIdDataCount;
            ++signalId, ++pSiteIdData
    )
    {
        csc::UINT32 siteId = *pSiteIdData;
        
        if( siteId & noSiteIdBitValue )
        {
            continue;
        }
        
        
        //the qualSites32 will contain information about 32 sites
        csc::UINT32 qualSites32;

        //get 32-sites' group value
        qualSites32 = *(pSiteQualData + ( (int) siteId  / 8 ) );
        
        //check if the site is qualified
        csc::UINT32 qualSiteIdBitNumber;
        
        //get siteId's qualification bit number
        qualSiteIdBitNumber = siteId  % 32;
        
        //shift 1 by sit's bit number and AND it with its 32-group value
        if( ( 1 << qualSiteIdBitNumber ) & qualSites32 )
        {
            //the siteId is qualified
            
            //check if the signalId is also qualified
            if( qualSignalList.end() != std::find( qualSignalList.begin(), qualSignalList.end(), signalId ) )
            {
                //the signalId is found in the qualifyed signal, values: that means, the signalId is QUALIFIED!
                qualChannelList.push_back( signalId );
            }            
        }
    }
}
*/
//<<Channel processing methods

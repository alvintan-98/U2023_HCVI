#include "CSCRegSimRegister.h"

using namespace std;
using namespace csc;

RegisterDescExt::RegisterDescExt( const RegisterDesc& desc )
    :RegisterDesc( desc )
{
    //Here, we need to change/reset the address to be unique for all OMNI, IC, MC, BI and ASICS sections.
    csc::UINT32 addr = RegSimManager::removeBIAddressShift( this->address );
    m_uniqueAddress = RegSimManager::GetUniqueRegAddress( section, addr );
}

/**********************************************************************/
//>>RegAttribute class methods
RegAttribute::RegAttribute( const RegisterDescExt* pDesc )
    :m_pBaseRegDesc( 0 )
{
    if( 1 != pDesc->bitfield )
    {
        m_pBaseRegDesc = pDesc;
    }
    else
    {
        m_bitFields.push_back( pDesc );
    }
}

bool RegAttribute::addBitField( const RegisterDescExt* pBitField )
{  
    if( 1 == pBitField->getDesc().bitfield )
    {
        m_bitFields.push_back( pBitField ); 
    }
    else
    {
        if( 0 == m_pBaseRegDesc )
        {
            m_pBaseRegDesc = pBitField;
        }
        else
        {
            return false;
        }
    }
    
    return true;
}

RegAttribute::~RegAttribute()
{
    SKIP_DATAMAP_NOTUSED_WARNING;
    
    //>>free bit-field instanses
    std::vector<const RegisterDescExt* >::iterator iter;
    
    for(    iter = m_bitFields.begin();
            iter != m_bitFields.end();
            ++iter
    )
    {
#ifdef DEBUG_ALLOC        
        cout << "RegAttribute::~RegAttribute(): Going to free bitfield"
            << " name=" << (**iter).name
            << endl;
#endif     
        delete (*iter);
    }
    //<<
    
    //>>free non-bitfield instance
#ifdef DEBUG_ALLOC        
        cout << "RegAttribute::~RegAttribute(): Going to free main"
            << " name=" << m_pBaseRegDesc->name
            << endl;
#endif     
    delete m_pBaseRegDesc;
    //<<    
}

//<<RegAttribute class methods
/**********************************************************************/

/**********************************************************************/
//>>Register class methods
Register::Register(
	const RegAttribute* pRegAttrib,
    csc::UINT16 module,
    csc::UINT16 slot,
	const IDumpSingleReg& dumper
)
    :m_pRegAttrib( pRegAttrib ),
	m_dumper( const_cast<IDumpSingleReg&>(dumper) ),
    m_module( module ),
    m_slot( slot ),
	m_memoryTypeDataCount( 0 ),
    m_pMemory( 0 ),	
    m_pParentRegister( 0 ),
    m_parentOffset( 0 ),
    m_isAllocated( false )
{
#ifdef DEBUG_PRINT
    if( 0 == m_pRegAttrib )
    {
        cout << "Register::Register() ASSERT: m_pRegAttrib is 0" << endl;
        throw "Register::Register() ASSERT: m_pRegAttrib is 0";
    }
#endif

    if( BI == m_pRegAttrib->getDescExt().section
        || ASICS == m_pRegAttrib->getDescExt().section )
    {
        return;
    }
    
    //>>set m_memoryTypeDataCount value 
    switch( m_pRegAttrib->getDescExt().section ) 
    {
    case OMNI:
        m_memoryTypeDataCount = Omni_IC_Count;//2
        break;
    case MCFPGA:
        m_memoryTypeDataCount = MemCtrl_IC_Count;//2
        break;
    default:
        m_memoryTypeDataCount = Default_IC_Count;//1
        break;
    }
    //<<
    
    //>>Iterate on all registers and create/update parent-subregister relationships
    addToHierarchy();
    //<<
    
    //there are not any BI or ASICS register having channels
    if( true == isChannelRegister() )
    {
        m_qualChannels.reserve( MAX_CHANNEL_NUM );
    }
}

csc::UINT32 Register::getMemoryDataCount() const
{            
    csc::UINT32 dataCount = m_memoryTypeDataCount * getDataSize();
     
    //is channel supported
    if( 1 == getAttribute().getDescExt().chnl )
    {
        dataCount *= MAX_CHANNEL_NUM;
    }
    
    return dataCount;
}

void Register::addParent( Register* pParent )
{
    //TODO, review the case when the parent is set
    if( 0 != m_pParentRegister )
    {
        if( A_VMC_CMM_MSK != m_pParentRegister->getGenericAddress() )
        {
            cout << ">>>ASSERT: this object already has parent:"  << endl;
            cout << "this: " << (*this) << endl;
            cout << "parent" << (*m_pParentRegister) << endl;
            cout << "<<<ASSERT" << endl;
        }
            
        return;
    }
    
    //1) set parent
    m_pParentRegister = pParent;   
    
    //2) add "this" to parents sub-registers
     pParent->m_subRegisters.push_back( this );
    
    //3) atomically
    //   a) increment m_parentOffset by "thisAddress - parentAddress": thisAddress >= parentAddress
    //   b) set m_pMemory to parent's m_pMemory
    m_parentOffset = getUniqueAddress() - pParent->getUniqueAddress();
    m_pMemory = pParent->m_pMemory;
}

const Register* Register::getParent()const
{
    return ( 0 != m_pParentRegister  ? m_pParentRegister : this );
}

void Register::addToHierarchy()
{
    /*>>Find parrent register by start address: this is possible, because the all registered are created by accending starting addresses,
    and all subregisters could be created only after their parrent refister creation
    If parent register found, then the current register is subregister. No extra memory allocation is needed. The current subregister's staring offset should be added to its parrent.
    */    
    csc::UINT32 uniqueAddress = getUniqueAddress();
    csc::UINT32 size = getDataSize();
    csc::UINT16 boardID;
    Register* pCurrentReg = 0;
    csc::UINT32 currentAddress;
    csc::UINT32 currentSize;
        
    RegSimManager::getBoardID( m_module, m_slot, boardID );    
    MapAddressToRegister& addressToRegMap = RegSimManager::getInstance().m_mapBoardToAddressToParentRegisters[ boardID ];
    MapAddressToRegister::iterator iter;
    
   
    for(    iter = addressToRegMap.begin();
            iter !=  addressToRegMap.end();
            ++iter
    )    
    {
        pCurrentReg = iter->second;
        currentAddress = iter->first;
        currentSize = pCurrentReg->getDataSize();
                                    
        if( uniqueAddress <= currentAddress
            && ( uniqueAddress + size ) >= ( currentAddress +  currentSize ) )
        {            
            //>>"this" is parent of current 
            pCurrentReg->addParent( this );
            //<<
        }
        else if( uniqueAddress > currentAddress && ( uniqueAddress + size ) <= ( currentAddress +  currentSize  ) )
        {
            //>>current is parent of "this"
            addParent( pCurrentReg );
            //<<             
        }
        
//>>DEBUGGING 
        if( uniqueAddress == currentAddress )
        {          
            if( 0 !=  getAttribute().getDescExt().getWriteEnableBits().size() 
                || 0 != pCurrentReg->getAttribute().getDescExt().getWriteEnableBits().size()
            )
            {
                cout << ">>>WARNING: possible collision of w-enable bits for same register-address:" << endl;
                cout << "Reg1:" << getAttribute().getDescExt().name << endl; 
                cout << "Reg2:" << pCurrentReg->getAttribute().getDescExt().name << endl;            
                cout << "<<<WARNING" << endl;            
            }
                  
            if( getAttribute().getDescExt().r_only != pCurrentReg->getAttribute().getDescExt().r_only 
                || getAttribute().getDescExt().w_only != pCurrentReg->getAttribute().getDescExt().w_only
            )
            {
                cout << ">>>WARNING: different read/write bits for the same register-address:" << endl;
                cout << "Reg1:" << getAttribute().getDescExt().name
                    << " R_only=" << ( getAttribute().getDescExt().r_only ? "TRUE" : "FALSE") 
                    << " W_only=" << ( getAttribute().getDescExt().w_only ? "TRUE" : "FALSE") 
                    << " Parent=" << ( m_pParentRegister ? "TRUE" : "FALSE" )
                    << " Address=0x" << hex << getGenericAddress() << dec                 
                    << endl; 
                cout << "Reg2:" << pCurrentReg->getAttribute().getDescExt().name
                    << " R_only=" << ( pCurrentReg->getAttribute().getDescExt().r_only ? "TRUE" : "FALSE") 
                    << " W_only=" << ( pCurrentReg->getAttribute().getDescExt().w_only ? "TRUE" : "FALSE") 
                    << " Parent=" << ( pCurrentReg->m_pParentRegister ? "TRUE" : "FALSE" )
                    << " Address=0x" << hex << pCurrentReg->getGenericAddress() << dec                 
                    << endl;            
                cout << "<<<WARNING" << endl;  
            } 
        }
//<<DEBUGGING              
    }       
}

void Register::initMemory()
{
#ifdef DEBUG_PRINT
    cout << "Register::initMemory() >>> register name="<< m_pRegAttrib->m_pBaseRegDesc->name << endl;

    if( ASICS == m_pRegAttrib->getDescExt().section )
    {
        //ASICS registers shound not have any memory
        throw "ASICS registers shound not have any memory";
    }        
#endif
    

    //The initMemory() can be called multipally from fillData_HW; allocate only for the first time 
    if( 0 == m_pMemory )
    {
        csc::UINT32 dataCount = 0;
        csc::UINT32* pData = 0;
        
        
        if( BI == m_pRegAttrib->getDescExt().section )
        {
            dataCount = getMemoryDataCount();
            //>>set m_pMemory to point to m_boardToBISpaceMap[ boardID ] by non-PCI address/offset
            csc::UINT32 biRegisterOffset;
            csc::UINT16 boardID;
                
            RegSimManager::getBoardID( m_module, m_slot, boardID );            
            biRegisterOffset = RegSimManager::removeBIAddressShift( m_pRegAttrib->getDescExt().getGenericAddress() ); 
            m_pMemory = RegSimManager::getInstance().m_boardToBISpaceMap[ boardID ]->getDataPtr( biRegisterOffset );
            //<<
            
            pData = m_pMemory;
        }
        else//non BI registers
        {
             //>>Allocate memory if needed; do it only for parent
            Register* pReg = const_cast< Register* >( getParent() ); 
    
            dataCount = pReg->getMemoryDataCount();
			delete [] pReg->m_pMemory;
            pReg->m_pMemory = new csc::UINT32[ dataCount ];
            pReg->m_isAllocated = true;
            
            pData = pReg->m_pMemory;
        }

        //>>reset the register memory to non-initialised value
        for(    csc::UINT32 i = 0;
                i < dataCount;
                ++i
        )
        {
            *( pData + i ) = NON_INITIALIZED_DATA_VALUE;
        }
        //<<reset the register memory to non-initialised value        
    }     
}

Register::~Register()
{
    if( true == m_isAllocated )
    {
#ifdef DEBUG_ALLOC        
        cout << "Register::~Register(): Going to free memory"
            <<  (*this)
            << endl;
#endif     
        delete[] m_pMemory;
        m_isAllocated = false;
    }
}

bool Register::isReadOnly()const
{
    return ( getAttribute().getDescExt().r_only );
}

bool Register::isWriteOnly()const
{
    return ( getAttribute().getDescExt().w_only );
}
   
bool Register::getDataByChipId(
		IN ChipId chipId,
		IN csc::UINT32 dataOffset,
		IN short channel,
		OUT csc::UINT32*& pData,
		OUT csc::UINT32& dataCount,
        int a_iQ
)const
{
    if( true == isChannelRegister() )
    {
        //If register is channel and, channel is not in 0 to 95 range, returns FALSE
        if( false == ( 0 <=channel
            && channel < MAX_CHANNEL_NUM ) )
        {
            return false;
        }
    }

     //>>get pointer to data     
/*The format of data in memory
        Ch0      ...       Ch47             Ch48      ...       Ch95      
   w1  ...  wN   ...  w1   ...  wN      w1  ...  wN   ...  w1   ...  wN   
|_____|___|_____|...|_____|___|_____||_____|___|_____|...|_____|___|_____|
\                                  / \                                  /
                 IC0                                  IC1
*/   
    const Register* pReg = getParent();    
    csc::UINT32 parentSize = pReg->getDataSize();          
    csc::UINT32 offset = 0; 
    
    if( true != isChannelRegister() )
    {
        //>>offset of IC0 or IC1 data beginning
        if ( (chipId == 1) && (parentSize == 96)){
            offset = parentSize/2;
        }
        else{
            if (a_iQ == 1)
                offset = parentSize * 0;
            else
                offset = parentSize * chipId;                   
        }
    }
    else
    {
        /*
        For channel registers, we do not need process the chipId because the channel-values are 
        absolute( from 0 to 95), see these value processing in RegSimManager::getQualSignals()
        */                  
        offset = parentSize * channel;        
    }
       
    offset += m_parentOffset + dataOffset;    
    pData = pReg->m_pMemory + offset; 
    //<<get pointer to data  

    //>>get not occupied data count
    dataCount = getDataSize() - dataOffset;
    //<<
#ifdef DEBUG_PRINT
    if( 0 == dataCount )
    {
        cout << "Register::getDataByChipId() ASSERT: dataCount==0 " << static_cast<const Register&>(*this) << endl;
        return false;
    }

    csc::UINT32 byteOffset = memoryDataOffset * UINT32_SIZE;
    
    if( dataByteCount <= byteOffset )
    {
        cout << "Register::getDataByChipId() ASSERT:"
            << " dataOffset=" << (int)dataOffset
            << " dataCount=" << (int)dataCount
            << " dataOffset=" << (int)dataOffset
            << " byteOffset=" << (int)byteOffset
            << " " << static_cast<const Register&>(*this) << endl;
        return false;
    }
#endif

    return true;
}

void Register::removeWriteEnablingBits( 
    IN OUT csc::UINT32& data 
)const
{
//return; //TODO: review, why I commented-out this line?
#ifdef DEBUG_PRINT
    cout << "Register::removeWriteEnablingBits>>>" << endl;
    cout << "\t" << "Input data=" << hex << (int)data << dec << endl;
#endif


    const std::vector<const CSCWriteEnableBitData*>& eBitsDataList = getAttribute().getDescExt().getWriteEnableBits();
    std::vector<const CSCWriteEnableBitData*>::const_iterator iter;   

    for(    iter = eBitsDataList.begin();
            iter != eBitsDataList.end() && 0 != data;
            ++iter )
    {
        const CSCWriteEnableBitData& webInfo = **iter;

#ifdef DEBUG_PRINT
        cout << "\t" << "remove EBits: " << webInfo << endl;
#endif

        CSCWriteEnableBitMap::removeWriteEnableBits( webInfo, data );

#ifdef DEBUG_PRINT
        cout << "\t" << "after EBits remove=" << hex << (int)data << dec << endl;
#endif
    }

#ifdef DEBUG_PRINT
    cout << "\t" << "Out data=" << hex << (int)data << dec << endl;
    cout << "Register::removeWriteEnablingBits<<"<< endl;
#endif
}

//Non-virtual dump function
void Register::dump(
    OUT std::ostream& outStream,
    IN RegPage page,
    IN csc::UINT32 offset,
    IN csc::UINT32 length,
    IN int wordsPerLine,
    IN int maxLineCount
)
{
    m_dumper.dump(
        *this,
        outStream,
        page,
        offset,
        length,
        wordsPerLine,
        maxLineCount
    );
}

ChipType Register::getChipType() const
{
     ChipType retValue;
     
     switch( m_pRegAttrib->getDescExt().section )
     {
     case OMNI:
        retValue = ChipType_OMNI;
        break;
     case MCFPGA:
        retValue = ChipType_MC;
        break;
     case IC:
        retValue = ChipType_IC;
        break;             
     }
     
     return retValue;    
}
//<<Register class methods
/**********************************************************************/



/**********************************************************************/
//>>Output operators
ostream& operator<<( ostream& out,const RegisterDescExt& obj )
{
/*
    out << "Register extended description:" << endl;
    
    out << "\t" 
        << " name=" << obj.name 
        << " address=0x" << hex << obj.getGenericAddress() << dec
        << " uniqueAddress=0x" << hex << obj.getUniqueAddress() << dec
        << " mask=0x" << hex <<obj.mask << dec 
        << " size=" << obj.size 
        << " msb=" << (int)obj.msb 
        << " lsb=" << (int)obj.lsb 
        << " numberOfBits=" << (int)obj.nBits 
        << " isBbitfield=" << ( (int)obj.bitfield ? "TRUE": "FALSE" )
        << endl;
    out << "\t" 
        << " memoffset=" << (int)obj.memoffset 
        << " section=0x" <<  hex << (int)obj.section << dec
        << " channel=" << ( (int)obj.chnl ? "TRUE": "FALSE")
        << " readOnly=" << ( (int)obj.r_only ? "TRUE": "FALSE" )
        << " writeOnly=" << ( (int)obj.w_only ? "TRUE": "FALSE" )
        << " noBurstRead=" << ( (int)obj.noburstread ? "TRUE": "FALSE" )
        << " noBurstWrite=" << ( (int)obj.noburstwrite ? "TRUE": "FALSE" );

    return out;
*/    
    out << "Register extended description:" << endl;
    
    out << "\t" 
        << " name=" << obj.name 
        << " address=0x" << hex << obj.getGenericAddress() << dec
        << " size=" << obj.size  
        << " isBbitfield=" << ( (int)obj.bitfield ? "TRUE": "FALSE" )
        << " readOnly=" << ( (int)obj.r_only ? "TRUE": "FALSE" )
        << " writeOnly=" << ( (int)obj.w_only ? "TRUE": "FALSE" )
        << " noBurstRead=" << ( (int)obj.noburstread ? "TRUE": "FALSE" )
        << " noBurstWrite=" << ( (int)obj.noburstwrite ? "TRUE": "FALSE" );

    return out;
}

ostream& operator<<( ostream& out,const RegAttribute& obj )
{
    out << "Register attribute:" << endl;
    out << "\t base: " << *(obj.m_pBaseRegDesc);
    out << endl;
    
    if( 0 == obj.m_bitFields.size() )
    {
        return out;
    }
    
    out << "\t >>> Bitfields: " << endl;
    
    std::vector<const RegisterDescExt* >::const_iterator iterBitfield;
    for(    iterBitfield = obj.m_bitFields.begin();
            iterBitfield != obj.m_bitFields.end();
            ++iterBitfield
    )
    {
        out << (**iterBitfield) << endl;
    }
    
    out << endl << "\t <<< Bitfields: " << endl;            
    return out;
}

ostream& operator<<( ostream& out,const Register& obj )
{
/*
    out << "Register:" << endl;
    cout << "\t" << static_cast<const RegAttribute&>(*(obj.m_pRegAttrib)) << endl;
    cout << "\t" << "memory=0x" << hex << (int)obj.m_pMemory << dec
        << " isAllocated=" << ( obj.m_isAllocated ? "TRUE": "FALSE")
        << " module=" << (int)obj.m_module
        << " slot=" << (int)obj.m_slot;
        
#ifdef DEBUG_PRINT
   cout << " dataCount=" << (int)obj.getDataSize()
        << " memoryDataCount=" << (int)obj.getMemoryDataCount()
        << " parentOffset=" << (int)obj.m_parentOffset
        << endl;
         
        cout << ">>> Subregisters:" << endl;        
        std::vector < Register* >::const_iterator iterSubRegs;
        for(    iterSubRegs = obj.m_subRegisters.begin();
                iterSubRegs != obj.m_subRegisters.end();
                ++iterSubRegs
        )
        {
            cout<< (**iterSubRegs) << endl;
        } 
        cout << "<<< Subregisters:" << endl;        
#endif        
*/
    out << "Register:" << endl;
    cout << "\t" << static_cast<const RegAttribute&>(*(obj.m_pRegAttrib)) << 
            " parentOffset=" << (int)obj.m_parentOffset
    << endl;
    
    if( 0 == obj.m_subRegisters.size() )
    {
        return out;
    }
    
    cout << ">>> Subregisters:" << endl;        
    std::vector < Register* >::const_iterator iterSubRegs;
    for(    iterSubRegs = obj.m_subRegisters.begin();
            iterSubRegs != obj.m_subRegisters.end();
            ++iterSubRegs
    )
    {
        cout<< (**iterSubRegs) << endl;
    } 
    cout << "<<< Subregisters:" << endl;  
        
    return out;
}
//<<Output operators
/**********************************************************************/


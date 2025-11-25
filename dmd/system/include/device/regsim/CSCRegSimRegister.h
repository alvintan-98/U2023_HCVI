#ifndef _REG_SIM_REGISTER_H_
#define _REG_SIM_REGISTER_H_

#include <ostream>
#include <vector>
#include "dmd_addr_impl.h"
#include "CSCRegSimDump.h"

/*
The RegisterDesc structure is fdefined in dmd_addr_impl.h

struct RegisterDesc
{
	const char* name;
	UINT address;
	UINT mask;
	UINT size;
	BYTE msb;
	BYTE lsb;
	BYTE nBits;
	BYTE memoffset;
	BYTE section;
	BYTE bitfield : 1;
	BYTE chnl : 1;
	BYTE r_only : 1;
	BYTE w_only : 1;
	BYTE noburstread : 1;
	BYTE noburstwrite : 1;
};
*/

class CSCWriteEnableBitData;

/*
The extended register description must contain base descrioption and may contain CSCWriteEnableBitData
*/
class RegisterDescExt: public RegisterDesc
{
public:
    /*
    Class constructor. The object can't co-exist without RegisterDesc object
	*/
	RegisterDescExt( const RegisterDesc& desc );   

	/*
    The function returns description object
	*/
	const RegisterDesc& getDesc() const
	{
	    return (*this);
	}

	/*
    The function adds enable-bit info to RegisterDescExt object
	*/
	void addEnableBitData( const CSCWriteEnableBitData* pWriteEnableBitData )
	{
	    m_writeEnableBits.push_back( pWriteEnableBitData );
	}

    /*
    The function returns vector of all enable-bit info
	*/
    const std::vector<const CSCWriteEnableBitData*>& getWriteEnableBits() const
    {
        return m_writeEnableBits;
    }

    bool isSupportDoublePaging() const
	{
	    return (OMNI == getDesc().section || MCFPGA == getDesc().section);
	}

    csc::UINT32 getUniqueAddress() const
    {
        return m_uniqueAddress;
    }

    csc::UINT32 getGenericAddress() const
    {
        //Returns base class address
        return address;
    }

    /*
    Define output operator<<() friend to Register class to access private members
    */
    friend std::ostream& operator<<( std::ostream& out,const RegisterDescExt& obj );

private:
    //ChipType independent address value
    csc::UINT32 m_uniqueAddress;

	//The pointers of m_writeEnableBits should not be freed
	std::vector<const CSCWriteEnableBitData*> m_writeEnableBits;

	// register class path
	const char* m_classPath;	//skip for now
};

/**********************************************************************/
//>>RegAttribute class
class RegAttribute
{
public:
    /*
    Class cctor. Attribut should have pointer to base extended register, and can also have bit-field(s)
	*/
	RegAttribute( const RegisterDescExt* pDesc );

	/*
    Class dctor
	*/
	~RegAttribute();

	/*
    The function adds bit field to the attribute. If bit field is the LARGES description for the register, it should be set to base,
	otherwise, it is a bit-field value
	*/
	bool addBitField( const RegisterDescExt* pBitField );

    /*
    The function returns all bit-fileds. To get the base description, the public base getDescExt() method is available
	*/
	const std::vector<const RegisterDescExt* >& getBitFields() const
	{
	    return m_bitFields;
	}

    csc::UINT32 getUniqueAddress() const
    {
        if( 0 != m_pBaseRegDesc )
        {
            return m_pBaseRegDesc->getUniqueAddress();
        }
        else
        {
            if(  0 == m_bitFields.size() )
            {
                throw "RegAttribute::getUniqueAddress() DESIGN ISSUE";
            }
            
            //all bitfield values are located from the same address, return first
            return m_bitFields[0]->getUniqueAddress();
        }
    }
        
	const RegisterDescExt& getDescExt() const
	{
	    return (*m_pBaseRegDesc);
	}
	
	bool isSupportDoublePaging() const
	{
	    return getDescExt().isSupportDoublePaging();
	}

    /*
    The function returns MASK value of the given register/bit-field name
    */
    bool getRegisterMask( 
        IN const std::string& regName,
        OUT csc::UINT32& regMask
    )const;

    /*
    The function returns LSB value of the given register/bit-field name
    */
    bool getRegisterLsb( 
        IN const std::string& regName,
        OUT csc::UINT08& regLsb
    )const;

    friend class Register;
    /*
    Define output operator<<() friend to RegAttribute class to access private members
    */
    friend std::ostream& operator<<( std::ostream& out,const RegAttribute& obj );

private:
	//Pointer to base RegisterDesc
	const RegisterDescExt* m_pBaseRegDesc;

	//Pointers to all bit-field objects
	std::vector<const RegisterDescExt* > m_bitFields;
};
//<<RegAttribute class
/**********************************************************************/

typedef csc::UINT32 DefaultMemory[Default_IC_Count];
typedef csc::UINT32 OmniMemory[Omni_IC_Count];
typedef csc::UINT32 MemCtrlMemory[MemCtrl_IC_Count];

const csc::UINT32 DefaultMemoryDataCount = sizeof(DefaultMemory)/UINT32_SIZE;
const csc::UINT32 OmniMemoryDataCount = sizeof(OmniMemory)/UINT32_SIZE;
const csc::UINT32 MemCtrlMemoryDataCount = sizeof(MemCtrlMemory)/UINT32_SIZE;

class Register
{
public:
    Register(
	    const RegAttribute* pRegAttrib,
        csc::UINT16 module,
        csc::UINT16 slot,
		const IDumpSingleReg& dumper = (DefaultRegisterDumper::getInstance() )
	);

	/*
    Virtual desctructor is needed to free allocated memory in derived classes
	*/
	virtual ~Register();

    const std::string getName()
    {
        return getAttribute().getDescExt().name;
    }
    /*
    Returns unique register address for OMNI, IC, MC, BI and ASICS sections.
	*/
	csc::UINT32 getUniqueAddress() const
	{
        return m_pRegAttrib->getUniqueAddress();
	}

    /*
    Returns generic register address for OMNI, IC, MC, BI and ASICS sections.
	*/
	csc::UINT32 getGenericAddress() const
	{
	    return getAttribute().getDescExt().getGenericAddress();
	}

    std::string getName() const
    {
        return m_pRegAttrib->m_pBaseRegDesc->name;
    }
    
    const std::vector<const RegisterDescExt* >& getBitFields() const
	{
	    return m_pRegAttrib->getBitFields();
	}
    /*
    Returns register attribute
	*/
    const RegAttribute& getAttribute() const
	{
	    return *m_pRegAttrib;
	}
   
    bool isReadOnly()const;
    bool isWriteOnly()const;
    
	/*
    Returns pointer to register data for read/writing
	*/
    bool getDataByChipId(
		    IN ChipId chipId,
		    IN csc::UINT32 dataOffset,
		    IN short channel,
		    OUT csc::UINT32*& pData,
		    OUT csc::UINT32& dataCount,
            int a_iQ = -1
    )const;
    
	/*
    Returns data size in bytes
	*/
	csc::UINT32 getDataByteSize() const
	{
	    //do not use DEFAULT_DATA_COUNT here
	    return getDataSize() * UINT32_SIZE;
	}
  
    const std::vector<short>& getQualChannels()
    {
        return m_qualChannels;
    } 
    
	//Non-virtual dump function
	void dump(
	    OUT std::ostream& outStream,
		IN RegPage page,// = RegPage_NONE, //-1 by default
		IN csc::UINT32 offset,// = 0, //0 by default
		IN csc::UINT32 length,// = 0xFFFFFFFFF,//some max value by default
		IN int wordsPerLine,// = A_NEGATIVE_NUMBER, //-1 by default
		IN int maxLineCount// = A_NEGATIVE_NUMBER,  //-1 by default
	);

    /*
    The function removes all bits write enabling bits. This is done because all(tested by generateReadBackScriptForBringup()) 
    registers are non-ReadBackable. 
    Becase WriteEnabling is only applied to single word register, the in-out argument is UINT32 word
    */
    void removeWriteEnablingBits( IN OUT csc::UINT32& data )const;

    /*
    Define output operator<<() friend to Register class to access private members
    */
    friend std::ostream& operator<<( std::ostream& out, const Register& obj );

    //TODO: move to private after debugging
    bool isChannelRegister() const
	{
	    return ( 1 == m_pRegAttrib->getDescExt().getDesc().chnl );
	}
    
    /*
    Returns data size in bytes
	*/
	csc::UINT32 getDataSize() const
	{
	    //do not use DEFAULT_DATA_COUNT here
	    return m_pRegAttrib->getDescExt().getDesc().size;
	}

    csc::UINT32 getMemoryDataCount() const;
    
    /*
    The initMemory() function sets register's m_pMemory member if it is not initilized: is 0.    
    For BI registers, the pointer is got from bulk memory.
    For non-BI registers, parent register is got and needed memory is allocated.
    For both cases, the memory is initilised with 0s(see NON_INITIALIZED_DATA_VALUE).
    */
    void initMemory();

    ChipType getChipType()const;
    
    friend class UT_RegSim;
    friend class RegSimManager;
    
private:

    void addParent( Register* pParent );   
    const Register* getParent()const; 
    void addToHierarchy();

    
    csc::UINT32 getModule() const { return m_module; };
    csc::UINT32 getSlot() const { return m_slot; };


    //TODO: remove csc::UINT32 getMemoryDataOffset( csc::UINT32 dataOffset );
    //TODO: remove csc::UINT32* getMemoryPtr() const;

    //>>members
	const RegAttribute* m_pRegAttrib;
    IDumpSingleReg& m_dumper;

    csc::UINT16 m_module;
    csc::UINT16 m_slot;
	//>>Memory members
    
/*The format of data in memory
        Ch0      ...       Ch47             Ch48      ...       Ch95      
   w1  ...  wN   ...  w1   ...  wN      w1  ...  wN   ...  w1   ...  wN   
|_____|___|_____|...|_____|___|_____||_____|___|_____|...|_____|___|_____|
\                                  / \                                  /
                 IC0                                  IC1
*/ 
 
    csc::UINT16 m_memoryTypeDataCount;  //1 or 2: only IC0 or  both IC0 and IC1
    csc::UINT32* m_pMemory;
    std::vector < Register* > m_subRegisters;
    Register* m_pParentRegister;
    csc::UINT32 m_parentOffset;
    bool m_isAllocated;    
    //>>Memory members
    
    std::vector<short> m_qualChannels;
    //<<members
};

std::ostream& operator<<( std::ostream& out,const RegisterDescExt& obj );
std::ostream& operator<<( std::ostream& out,const RegAttribute& obj );
std::ostream& operator<<( std::ostream& out,const Register& obj );
#endif //_REG_SIM_REGISTER_H_

#ifndef _REG_SIM_MANAGER_H_
#define _REG_SIM_MANAGER_H_

#ifndef IN
    #define IN
#endif

#ifndef OUT
    #define OUT
#endif

#ifndef INOUT
    #define INOUT
#endif

#include <vector>
#include <map>
#include <string>
#include <fstream>
#include <ostream>
#include <iostream>
#include <iomanip>
#include "CSCBasicTypes.h"

class ActionPropagationManager;
class RegSimDRAMs;
class AssocciativeMemory;
class BulkMemory32BitWord;

typedef enum 
{
	//This is the replication of UTL_DMD_SIMULATOR_TYPES enum
	DMD_DPIN96 = 1,
		DMD_DPIN96_16,
		DMD_DPIN96_32,
	//add a new instrument type/and subtype for each new simulator 
}DMD_SIMULATOR_TYPES;

//V:\hhovsepy_DMD_Eureka_Fix0_rh3\dmd\system\include\rtlib\ktypes.h(92):#define DB_TO_PCI_ADDR  2
const unsigned short UINT32_SIZE = sizeof( csc::UINT32 );
const unsigned short DEFAULT_DATA_COUNT = 1;

/*NON_INITIALIZED_VALUE is the default value for all register/memories which is set at RegSim initialization
HW uses 0xBAD1FFFF
TODO: currently, the 0xBAD1FFFF causes segmentation fault, thus 0 is useds
*/
const csc::UINT32 NON_INITIALIZED_DATA_VALUE = 0x0;//0xBAD1FFFF;
//const csc::UINT32 PE_DIE_ID_VENUS2R3 = 0x663;

/*>>The "RegisterDesc" and "RegisterDesc datamap[]" are both defined in dmd_addr_impl.h file.
If the dmd_addr_impl.h is included and datamap is not used, a compiler generates warning.
To suppress it the SKIP_DATAMAP_NOTUSED_WARNING makros will be included in files.
<<*/
#define SKIP_DATAMAP_NOTUSED_WARNING { const char* p = datamap[0].name; ++p;} 

const unsigned short MAX_SLOTS_PER_MODULE = 8;//TODO: review this number
const unsigned short MAX_MODULE_INDEX = 6 - 1;//KMAX_MODULE - 1
const unsigned short MAX_SLOT_INDEX = 40 - 1;//KMAX_SLOT - 1

const unsigned short MAX_CHANNEL_NUM_PER_PAGE = 48;
const unsigned short MAX_CHANNEL_NUM = 96;

const short DEFAULT_DISPLAY_WORD_COUNT = 1;
const short DEFAULT_DISPLAY_LINE_COUNT = 16;


const csc::UINT32 DEFAULT_REG_MASK = 0xFFFFFFFF;

//copied from CDPIN96RegDef.h
// DPIN96 Page Constant: TODO, use original file
const csc::UINT32 Page_Omni_0        =  0x0;
const csc::UINT32 Page_Omni_1        =  0x1;
const csc::UINT32 Page_Omni_All      =  0x3;
const csc::UINT32 Page_IC_0          =  0x4;
const csc::UINT32 Page_IC_All        =  0x7;
const csc::UINT32 Page_MemCtrl_0     =  0x8;
const csc::UINT32 Page_MemCtrl_1     =  0x9;
const csc::UINT32 Page_MemCtrl_All   =  0xB;
const csc::UINT32 Page_BroadCast     =  0x13;

typedef enum
{
    ChipType_OTHER = -1,//for 3,4,5,6 values
    ChipType_OMNI = 0,
    ChipType_IC = 1,
    ChipType_MC = 2,    
    ChipType_BrodCast = 7
}ChipType;

typedef enum
{
    ChipId_IC0 = 0,
    ChipId_IC1 = 1,
    ChipId_IC2 = 2,
    ChipId_BrodCast = 3
}ChipId;

const csc::UINT32 Default_IC_Count = 1;
const csc::UINT32 Omni_IC_Count = 2;
const csc::UINT32 MemCtrl_IC_Count = 2;

//>>API includes
//<<API includes

//Forward declarations
class RegAttribute;
class Register;
class RegSimManager;

//>>RegSim includes
#include "CSCRegSimManagerDumpParams.h"
#include "CSCWriteEnableBit.h"
//<<RegSim includes

typedef std::multimap< csc::UINT32, Register* > MapAddressToRegister;

class IReadWriteReg
{
public:
     virtual ~IReadWriteReg() {}

     virtual csc::UINT32 write(
    	IN csc::UINT16 module,
		IN csc::UINT16 slot,
		IN csc::UINT32 addr,
		IN const csc::UINT32* pData,
		IN csc::UINT32 dataCount,
		IN RegPage page
    ) = 0;


	virtual csc::UINT32 read(
	    IN csc::UINT16 module,
		IN csc::UINT16 slot,
        IN csc::UINT32 addr,
		OUT csc::UINT32* pData,
		IN csc::UINT32 dataCount,
		IN RegPage page
	) =0;
};

//HH>>singletone object
class RegSimManager : public IReadWriteReg, public IDumpReg
{
public:
	static RegSimManager &getInstance();

	bool RegisterDPin(
           unsigned short module 
		 , unsigned short slot );

	//>>IDumpReg methods
    bool setRedirectFile(
	    const std::string& filePath,
		bool isAppend   //FALSE by default
	);

    bool setBoardParams(
        unsigned short module,
        unsigned short slot
	);

    bool setOutputParams(
        unsigned int wordCount, //by default the value is 32
        unsigned int lineCount //by default the number is 7
	);
   
    void setPage(
       RegPage page
	);
   
    void defaultDump(
		Register* pRegister, 
		bool isRedirect,
		RegPage page, 
		const unsigned int addressOffset,
		unsigned int length,
		unsigned int offset, 
		unsigned int wordCount,
		unsigned int lineCount
	);
   
	void defaultDump(
		Register& pRegister, 
		bool isRedirect,
		RegPage page, 
		const unsigned int& addressOffset,
		unsigned int length,
		unsigned int offset, 
		unsigned int wordCount,
		unsigned int lineCount
	);
   
   	bool addChannels(
       const std::string& channels   
	);
    
	void dump(
	    unsigned int address,
		bool isRedirect,
		unsigned int offset, //0 by default
		unsigned int length
	);

	void dump(
	    const std::string& regName,
		bool isRedirect,
		unsigned int offset, //0 by default
		unsigned int length
	);

	void dumpBoard();

	void dumpAll();

    void dumpRawDRAM( unsigned int startVector, unsigned int vectorCount );
    //<<IDumpReg methods

	//>>IReadWriteReg methods
    csc::UINT32 write(
    	IN csc::UINT16 module,
		IN csc::UINT16 slot,
		IN csc::UINT32 addr,
		IN const csc::UINT32* pData,
		IN csc::UINT32 dataCount,
		IN RegPage page
    );
    /*
    In contrast to writing, there are no bit-field read operation.
    Single-words Registers are read completely: all 32 bits are read simultaniously. 
    */
	csc::UINT32 read(
	    IN csc::UINT16 module,
		IN csc::UINT16 slot,
        IN csc::UINT32 addr,
		OUT csc::UINT32* pData,
		IN csc::UINT32 dataCount,
		IN RegPage page
	);
	//<<IReadWriteReg methods

    //>>actionRegisterSingle: function to ease single-word register read/write
    csc::UINT32 actionRegisterSingle(
        IN bool isRead,
        IN csc::UINT16 boardId,
	    IN ChipType chipType,
        IN ChipId chipId,
        IN csc::UINT32 genericAddress,
        IN OUT csc::UINT32& data    
    );
    //<<actionRegisterSingle

    //void getDpin96BoardIds( std::vector<csc::UINT16>& boardIds ) const;

    //>>Utility static functions which are used by RegSim inner classes
    //TODO: rename to lowercase "Get..." fucntions    
    static csc::UINT32 GetUniqueRegAddress( csc::BYTE rt_section, csc::UINT32 genericAddress );
    static csc::UINT32 GetGenericRegAddress( csc::UINT32 uniqueAddress );
    static csc::UINT32 GetGenericPCIRegAddress( csc::UINT32 uniqueAddress );
    static csc::UINT32 GetUniqueRegAddressByChipType( ChipType chipType, csc::UINT32 genAddress );
    static void GetChipParams( IN RegPage page, OUT ChipType& chipType, OUT ChipId& chipId );
    //TODO: failed to define bellow functions inline! why ?!
    static csc::UINT32 removeBIAddressShift( csc::UINT32 pciAddr );//TODO: rename to removePCIAddressShift
    static csc::UINT32 addBIAddressShift( csc::UINT32 nonPciAddr );//TODO: rename to addPCIAddressShift
    //<<Utility functions which are used by RegSim inner classes

    static bool m_isDpin96AttribInitialized;

    //>>friend class declarations
    friend class Register;
    friend class UT_RegSim;//UT_RegSim class definitioin is not included, will effect only on UT_RegSim compilation    
    friend class UT_RegSimPVS;
    //<<
    
#ifdef OLD_DEBUG
    static csc::UINT32 m_total32BitDataCount;
    void initSectionStringMap();
    const char* getSectionString( csc::UINT16 section );
    void generateReadBackScriptForBringup();
    void printRegisterStatistics();

    static bool findRegister( csc::UINT32 rt_chipType, csc::UINT32 address, RegisterDesc*& pLastFound );
    static void printCrossRegisterStatistics();
    static void printChannelRegisterStatistics();
    //void printAllRegisters();
#endif
	static bool getBoardID(
        IN csc::UINT16 module,
        IN csc::UINT16 slot,
        OUT csc::UINT16& boardID
    );
private:
    //>>Ctor, Dctor
    //Private constructor to prevent 2nd instantiation
	RegSimManager();
    virtual ~RegSimManager();

    //<<
    
    //>>Interfaces to IDumpReg imlemenation       
    unsigned int getAllBoardIDs( 
        OUT std::vector<csc::UINT16>& boardIDs 
    ) const;
    
    bool getRegister(
        IN csc::UINT16 boardID,
        IN csc::UINT32 uniqueRowRegAddr,
        OUT Register*& pReg,
        OUT csc::UINT32& addressOffset
    ) const;
  
    friend class Propagate_VMC_PVL_STREAM;  

    //>>IDumpReg private methods
    unsigned short getBoardID() const;
    RegPage getPage()const;
    //<<IDumpReg private methods
    //>>Private methods which are used only inside RegSimManager
    bool findAttribute( csc::UINT32 uniqueRegAddr, RegAttribute*& pAttribute );    
	void InitializeDpin96Board( 
		unsigned short module, 
		unsigned short slot
	);
	//calls all Initialize-methods
	void InitializeDpin96Attributes();
	void InitializeDpin96Registers(
		unsigned short module, 
		unsigned short slot
	);
    void initializeDpin96RegisterMemories(
		unsigned short module, 
		unsigned short slot
	);
    //void initBoardMemories();
    //void initSpecialRegisters();
	//void InitializeRAMs();//TODO  

    //>>This write function is to be used inside RegSimManager only
    csc::UINT32 write(
    	IN csc::UINT16 boardID,
		IN csc::UINT32 nonPCIAddr,
		IN const csc::UINT32* pData,
		IN csc::UINT32 dataCount,
		IN ChipType chipType,
        IN ChipId chipId
    );

    csc::UINT32 read(
        IN csc::UINT16 boardID,
        IN csc::UINT32 nonPCIAddr,
        IN csc::UINT32* pData,
        IN csc::UINT32 dataCount,
        IN ChipType chipType,
        IN ChipId chipId
    );
    //<<
    
	bool getDpin96BoardID(
	    IN csc::UINT16 module,
		IN csc::UINT16 slot,
        OUT csc::UINT16& boardID
	)const;

    bool isDpin96BoardId(
        IN csc::UINT16 boardId
    )const;

    csc::UINT32 writeSingleChipType(
        IN csc::UINT16 boardID,
        IN ChipId chipId,
        IN csc::UINT32 addr,
        IN const csc::UINT32* pData,
        IN csc::UINT32 dataCount
    );

    csc::UINT32 readSingleChipType(
        IN csc::UINT16 boardID,
        IN ChipId chipId,
        IN csc::UINT32 addr,
        IN csc::UINT32* pData,
        IN csc::UINT32 dataCount
    );

    csc::UINT32 writeSingleChipId(
        IN csc::UINT16 boardID,
        IN ChipId chipId,
        IN csc::UINT32 addr,
        IN const csc::UINT32* pData,
        IN csc::UINT32 dataCount
    );

    csc::UINT32 readSingleChipId(
        IN csc::UINT16 boardID,
        IN ChipId chipId,
        IN csc::UINT32 addr,
        IN csc::UINT32* pData,
        IN csc::UINT32 dataCount
    );

    void actionBIPage( 
        IN bool isRead,
        IN csc::UINT16 boardID,
        IN OUT csc::UINT32& data
    );
    /*
    inline void writeBIPageValue( 
        IN csc::UINT16 boardID,
        IN csc::UINT32 data
    );

    inline void readBIPageValue( 
        IN csc::UINT16 boardID,
        OUT csc::UINT32& data
    );//const;
    */

    //>>channel processing methods
    bool getQualChannelList(
        IN csc::UINT16 boardID
        , IN ChipType chipType
        , IN ChipId chipTId
        , OUT std::vector<short>& qualChannelList
    );
    
    void actionChReg(
        IN bool isRead
        , IN csc::UINT16 boardID
        , IN ChipType chipType
        , IN ChipId chipId 
        , IN OUT csc::UINT32& regValue
    );   
    
    void getQualSignals(
        IN csc::UINT32 chRegValue
        , IN csc::UINT16 boardID 
        , IN ChipType chipType
        , IN ChipId chipId    
        , OUT std::vector<short>& qualSignalList
    );
    
    void addQualSignalToList(
        IN csc::UINT32 signalsBitList,
        IN csc::UINT16 firstChannel, 
        OUT std::vector<short>& qualSignalList
    );
    /* Quailified channel consept should be reviewed
    void getQualChannels(
        IN csc::UINT16 boardID, 
        IN std::vector<short>& qualSignalList,
        OUT std::vector<short>& qualChannelList
    );
    */
    //<<channel processing methods
    //<<Private methods which are used only inside RegSimManager
    
    
    //>>Test interfaces, which should be used only inside testes
    //<<Test interfaces, which should be used only inside testes
    

    //>>dump methods
    void memoryDump(
        const csc::UINT32* pData,
        csc::UINT32 dataCount,
        csc::UINT32 maxLineCount,
        csc::UINT32 maxWordCount,
        std::ostream& outStream
    )const;
    //<<

    //>>DPIN96 Maps
    std::vector< RegAttribute* > m_attrubutes;
	//Map of address and attributes. Attributes contain generic information and are not bind to any register specific data storage
    std::map< std::string, RegAttribute* > m_mapNameToAttrubute;

    //Map of register unique name to ChipType-independent register address
	std::map< std::string, csc::UINT32 > m_mapRegNameToAddress;

	//>>Map of all DPIN96 board registers. There is an instance for each register object for each board
	//Associative map-type for storing address to register linkage
	//TODO remove: typedef std::map< csc::UINT32, Register* > MapAddressToRegister;    
	std::map< csc::UINT16, MapAddressToRegister > m_mapBoardToAddressToParentRegisters;
    //<<
    
    //Map of all DPIN96 board registers. There is an instance for each register object for each board
    typedef std::map< std::string, Register* > MapNameToRegister;        
	std::map< csc::UINT16, MapNameToRegister > m_mapBoardToNameToRegisters;
	//<<Maps

    
    //std::map< csc::UINT16, AssocciativeMemory*> m_boardMemory;
    //<<DPIN96 Maps

    //>>Non DPIN96 maps: TODO: review!!!
    //No-init is required. 
    std::map< csc::UINT16, AssocciativeMemory* > m_nonDPIN96MemoryMap;
    //<<Non DPIN96 maps

	//Dump params
	CSCRegSimManagerDumpParams m_dumpParams;

    //Write enable bit map
    static CSCWriteEnableBitMap m_writeEnableBitMap;

#ifdef OLD_DEBUG
    std::map<csc::UINT16, const char*> m_sectionStrings;
#endif

    static csc::UINT32 MaxRegisterMinBitCount;//TODO:review
    
    std::map< csc::UINT16, BulkMemory32BitWord* > m_boardToBISpaceMap;
    
    static csc::UINT32 m_maxBIAddress;

    ActionPropagationManager& m_actPropMgr;
    RegSimDRAMs& m_DRAMs;
    //<<Private members
};

#endif //_REG_SIM_MANAGER_H_

#include "CSCInstrumentTypes.h"
#include <string>
#include "CSCRegSimRegister.h"

#include <cstring>
#include <cstdlib>

using namespace std;
using namespace csc;

/**********************************************************************/

//all default values for register dump initialed in constructer
CSCRegSimManagerDumpParams::CSCRegSimManagerDumpParams()
    :m_redirectFile(""),
    m_isFileAppend(false),
    m_dumpPage(RegPage_NONE),
    m_dumpModule( (csc::UINT16)-1),
    m_dumpSlot((csc::UINT16)-1),
    m_dumpBoardID(NUMINSTRUMENTS+1),
    m_dumpWordCount(DEFAULT_DISPLAY_WORD_COUNT),
    m_dumpLineCount(DEFAULT_DISPLAY_LINE_COUNT)	
{    
}

//>>CSCRegSimManagerDumpParams methods
bool CSCRegSimManagerDumpParams::setRedirectFile(
	const std::string& filePath,
	bool isAppend
)
{
    if(filePath.empty())
    {	
    	return false;
	  }	
    
    m_redirectFile = filePath;
    m_isFileAppend = isAppend;
    
    return true;
}

bool CSCRegSimManagerDumpParams::openRedirectFile( std::ofstream& fout )
{
    
    if( m_redirectFile.empty())
    {
    	return false; // file name is not set
  	}		
  	
	//check if user sets the isAppend bit
   	ios_base::openmode mode = ( m_isFileAppend ) ? ( ios_base::out | ios_base::app ) : ( ios_base::out );
  	
	//TODO: here should be the checking if the absolute path is given for file	
	fout.open( m_redirectFile.c_str(), mode );	
    if (!fout.is_open())
    {
      return false; //file open/create problmes
    }
        
    return true;
}

bool CSCRegSimManagerDumpParams::closeRedirectFile( std::ofstream& fout )
{
    fout.close();
    return true;
}

bool CSCRegSimManagerDumpParams::setBoardID(
	unsigned short boardID
)
{	
    if( m_dumpBoardID > NUMINSTRUMENTS )
    {
    	return false;
    }
 		
    m_dumpBoardID = boardID;
    return true;
}

bool CSCRegSimManagerDumpParams::setBoardParams(
	unsigned short module,
	unsigned short slot
)
{
	
    if( module > MAX_MODULE_INDEX || slot > MAX_SLOT_INDEX  )
    {
        return false;
    }
 		
    m_dumpBoardID = module * KMAX_SLOT + slot;
    return true;
}

unsigned short CSCRegSimManagerDumpParams::getBoardID() const
{
	/*
    if( m_dumpBoardID > NUMINSTRUMENTS ) //boardID is not set
    {
    	return false;
    }
  	*/
    
    return m_dumpBoardID;
    
}

bool CSCRegSimManagerDumpParams::setOutputParams(
	unsigned int wordCount,
	unsigned int lineCount
)
{
    if(wordCount < 1 || m_dumpLineCount < 1) //TODO: review not allowing values
    {
    	return false;
  	}	
  		
    m_dumpWordCount = wordCount;
	m_dumpLineCount = lineCount;
	
    return true;
}

unsigned int CSCRegSimManagerDumpParams::getWordCount()const
{
	return m_dumpWordCount;
}

unsigned int CSCRegSimManagerDumpParams::getLineCount()const
{
	return m_dumpLineCount;
}

void CSCRegSimManagerDumpParams::setPage( RegPage page )
{
    m_dumpPage = page;
}

RegPage CSCRegSimManagerDumpParams::getPage()const
{     
    return m_dumpPage;
}

bool CSCRegSimManagerDumpParams::addChannels(
       const std::string& channelList 
)
{
	m_channelList.clear();
	std::string str = "";
			
	for (unsigned int count = 0; count < channelList.size(); count++)
	{
		if ( channelList[count] == ',' )
		{
			m_channelList.push_back( (short)atoi(str.c_str()) );
			str = "";
		}
		else 
		{
			str += channelList[count];
		}		
	}

	m_channelList.push_back( (short)atoi(str.c_str()) ); //add the last channel
		
	return true;
	
}

void CSCRegSimManagerDumpParams::AddAllChannels()
{
	m_channelList.clear();
	
	for(int i = 0; i < 48; ++i)
		m_channelList.push_back(i);
}

void CSCRegSimManagerDumpParams::AddInvalidChannelNum()
{
	m_channelList.push_back( INVALID_CHANNEL_NUMBER );
}

void CSCRegSimManagerDumpParams::ClearChannels()
{
    m_channelList.clear();
}

CSCRegSimManagerDumpParams::~CSCRegSimManagerDumpParams()
{
    SKIP_DATAMAP_NOTUSED_WARNING;
}
//<<CSCRegSimManagerDumpParams methods
/**********************************************************************/
/**********************************************************************/
//>>IDumpReg method implementations
bool RegSimManager::setRedirectFile(
	const std::string& filePath,
	bool isAppend   //FALSE by default
)
{
    return m_dumpParams.setRedirectFile(filePath,isAppend);
}

bool RegSimManager::setBoardParams(
	unsigned short module,
	unsigned short slot
)
{
   return m_dumpParams.setBoardParams( module, slot );
}

unsigned short RegSimManager::getBoardID()const
{
   return m_dumpParams.getBoardID();
}

bool RegSimManager::setOutputParams(
	unsigned int wordCount, //by default the value is 32
	unsigned int lineCount //by default the number is 7
)
{
    return m_dumpParams.setOutputParams( wordCount,lineCount );
}

void RegSimManager::setPage(
    RegPage page   //RegPage_NONE by default
)
{
   m_dumpParams.setPage( page );
}

unsigned int RegSimManager::getPage()const
{
   return m_dumpParams.getPage();
}

bool RegSimManager::addChannels(
       const std::string& channelList 
)
{
	m_dumpParams.addChannels( channelList );
    return true;	
}

void RegSimManager::defaultDump(
		Register& pRegister, 
		bool isRedirect,
		RegPage page, 
		const unsigned int& addressOffset,
		unsigned int length,
		unsigned int offset, 
		unsigned int wordCount,
		unsigned int lineCount
)
{
	//unsigned int regSize = pRegister.getAttribute().getDescExt().getDesc().size;
	
	//get out-stream depending on the isRedirect parameter
	
    std::ostream* outStream = &cout;
    std::ofstream fout;
	
	//always redirect the dump if registre has more than 1 waord size
	//if( true == isRedirect || regSize > 8)
	if( true == isRedirect)
	{			
		if( false == m_dumpParams.openRedirectFile(fout) )
		{
			cout << "Error: cannot create/open file. Make sure that file name is set." << endl;
		    return;
		}	
		outStream = &fout;
		 
	}
	//dump register content into out-stream:
    pRegister.dump(
                *outStream,
                page,
                addressOffset + offset, //to dump register data by offset
                length,
                wordCount,
                lineCount
            );
  
  if( true == isRedirect)
	//if( true == isRedirect || regSize > 8)
    {
	    if( false == m_dumpParams.closeRedirectFile( fout ) )
		{
		    
			return;
		}
    }
	
}

void RegSimManager::dump(
	unsigned int regAddress,
	bool isRedirect,
	unsigned int offset,
	unsigned int length 
)
{
    cout << "ASSERT: RegSimManager::dump() not suppoerted." << endl;
    throw (-1);
#if 0
    Register* pRegister;
	csc::UINT32 addressOffset;
    std::vector<short> invalidChannelList;  
	std::vector<short> channelList; 

	m_dumpParams.getChannelList(channelList);
	
	
	
#ifdef DEBUG_K	
	cout << "BOARDID" << getBoardID()<<endl;
	cout << "PAGE" <<  getPage()<<endl;
	for(int i =0; i<channelList.size();++i)
	{
		cout << "CH " <<channelList[i] << endl;
	}
#endif   
    
		
	if( false == getRegister(
                    getBoardID(),
                    getPage(),
                    regAddress, 
                    channelList,
                    pRegister,//OUT
                    addressOffset,//OUT
                    invalidChannelList//OUT
                )
    )
    {
        cout << "DUMP ERROR: Incorrect input parameters for register dump." 
            << endl
            << "Make sure that the boardID and Page number are valid." //KD: review the need of this string
            << endl;
        return;
    }
	
	if(invalidChannelList.size() > 0)
	{
		cout << "The following channel numbers are invalid: " ;
		for(unsigned int i=0; i< invalidChannelList.size();i++)
		{
			cout << invalidChannelList[i] <<", ";
		}
		cout << endl;
		
	}
 
    defaultDump( 
        *pRegister, 
		isRedirect,
		getPage(), 
		addressOffset,
		length,
		offset,
		getWordCount(),
		getLineCount()
	);   
#endif//#if 0    
}

void RegSimManager::dump(
	const std::string& regName,
	bool isRedirect,
	unsigned int offset,
	unsigned int length
	)
{   
    cout << "ASSERT: RegSimManager::dump() 2 not suppoerted." << endl;
    throw (-1);
#if 0	
    Register* pRegister;
    std::vector<short> invalidChannelList; 
	std::vector<short> channelList; 
	
	m_dumpParams.getChannelList(channelList);

    if( false == getRegister(
                        getBoardID(),
                        getPage(),
                        regName, 
                        channelList,
                        pRegister,//OUT
                        invalidChannelList//OUT                 
                    )
    )
    {
        cout << "DUMP ERROR: Incorrect input parameters for register dump." 
            << endl
            << "Make sure that the boardID and Page number are valid." //KD: review the need of this string
            << endl;
        return;
    }

	defaultDump( 
        *pRegister, 
		isRedirect,
		getPage(), 
		0,
		length,
		offset,
		getWordCount(),
		getLineCount()
	);
#endif    
}

//HH>>TODO: does the dumpBoard work?
void RegSimManager::dumpBoard()
{
    unsigned short boardID = getBoardID();

    //TODO: Ask Hayk to write getALLRegAddressByBoardId() method to not use m_mapBoardToAddressToParentRegisters map directly
    //temporary solution
     
	std::map< csc::UINT16, MapAddressToRegister >::const_iterator iter;
    std::map< csc::UINT32, Register* >::const_iterator iter1;
    csc::UINT32 size;
	std::vector< RegPage > pageList;
    	
    unsigned int section;
    
    for( iter = m_mapBoardToAddressToParentRegisters.begin();
         iter != m_mapBoardToAddressToParentRegisters.end();
          ++iter )
    {
    		if(iter->first == boardID)
    		{
				for(iter1 =iter->second.begin(); iter1 != iter->second.end();++iter1)
				{
        		
					size = iter1->second->getDataByteSize();

					section = iter1->second->getAttribute().getDescExt().getDesc().section;
					
				 
#ifdef DEBUG
					cout << "Reg Name " << iter1->second->getAttribute().getDescExt().getDesc().name << endl;
					cout << "Reg Section " << section << " "; 
					cout << "Size" << size <<endl;
#endif
					//Skip burst
					if(iter1->second->getAttribute().getDescExt().getDesc().size > 1)
					{	
						//continue;
					}
					
					switch( section ) 
					{
						case OMNI:
						{
							pageList.push_back( Page_Omni_0 );
							pageList.push_back( Page_Omni_1 );
						}
						break;
						case MCFPGA:
						{
							pageList.push_back( Page_MemCtrl_0 );
							pageList.push_back( Page_MemCtrl_1 );
						}
						break;
						case IC:
						{
							pageList.push_back( Page_IC_0 );
						}
						break;
						case BI:
                        {
                            pageList.push_back( RegPage_BI );
                        }
                        break;
						case ASICS:
						{
							pageList.push_back( RegPage_ASICS );
						}
						break;
						default:
						{
                            continue;
                        }                            
					}
					
										
										
					if( true == iter1->second->isChannelRegister() )
					{
						m_dumpParams.AddAllChannels();
												
					}
					else
					{						
						m_dumpParams.AddInvalidChannelNum();
					}	
					
					
					for( unsigned int i =0; i < pageList.size(); ++i )
					{
						
						m_dumpParams.setPage( pageList[i] );
						
        		      	dump( iter1->second->getAttribute().getDescExt().getDesc().name,
							1, //isRedirect
							0, //offset
							size //lenght						
						);
						
					}				
                
                    /*>>clear page list, the list will be inititied with proper pages of 
                    the iteratable reigster
                    <<*/
                    pageList.clear();
                    
                    //>>clear channel list
                    m_dumpParams.ClearChannels();
                }
			}
    }
}

void RegSimManager::dumpAll()
{
    std::vector<csc::UINT16> boardIDs;
    std::vector<csc::UINT16>::const_iterator iter;
    
    getAllBoardIDs( boardIDs );
	
    for(iter = boardIDs.begin();
        iter != boardIDs.end();
        ++iter )
	{
		//Sets the Board ID by using the DumpPAram class member
        m_dumpParams.setBoardID(*iter);
		
        dumpBoard();
	}  
}

void RegSimManager::dumpRawDRAM( unsigned int vectorIndex, unsigned int vectorCount )
{   
    csc::UINT16 boardId;
    ChipType chipType;//this value wont be used
    ChipId chipId;


    boardId = getBoardID();
    RegSimManager::GetChipParams( getPage(), chipType, chipId );
    
    std::ostream* pOutStream = &cout;
    /*
	//>>always redirect DRAM dump   
    std::ofstream fout;
	if( false == m_dumpParams.openRedirectFile( fout ) )
	{
		cout << "Error: cannot create/open file. Make sure that file name is set." << endl;
	    return;
	}	
    //<<
    */

    *pOutStream << "BoardID:" << (unsigned int)boardId 
        << " MCFPGA:" << ( ChipId_IC0 == chipId ? "0":"1")
        << endl;

    //>>get current DRAM
    RegSimDRAM* pDRAM = 0;
    if( false == m_DRAMs.getDRAM( 
                            boardId,
                            pDRAM 
                        )
    )
    {
        return;
    }
    //<<get current DRAM

    //>>dump current DRAM from vectorIndex to vectorIndex + vectorCount
    pDRAM->dump( 
                chipId, 
                vectorIndex, 
                vectorCount, 
                *pOutStream 
            );
    //<<dump current DRAM
}

void RegSimManager::memoryDump(
    const csc::UINT32* pData,
    csc::UINT32 dataCount,
    csc::UINT32 maxLineCount,
    csc::UINT32 maxWordCount,
    std::ostream& outStream
)const
{
	csc::UINT32 lineCount = 0;
	csc::UINT32 offset = 0;
	const csc::UINT32* pSrcData;
	pSrcData = pData;
	
	for( csc::UINT32 j = 0; 
		 j < dataCount; 
		 ++j )
	{			
		if( j%maxWordCount == 0 )
		{		
			//start a new line 
			outStream << endl;
			lineCount++;
						
            /* review: remove address column - startAddress
			if(lineCount <= maxLineCount)
			{
				outStream << "0x" << uppercase << setfill('0') << setw(8)<< hex << startAddress+offset << dec;
				outStream << " ";
			}
            */
								
		}
		outStream << " ";
		
		if( lineCount > maxLineCount)
		{
			break; 
		}		
		
		//Print the data
		outStream << uppercase << hex << setfill('0') << setw(8) << *pData << dec;
		
		pData++;
		pSrcData++;
			
		offset += 4;			
	}	
			
	//outStream << endl;
}
//<<IDumpReg method implementations
/**********************************************************************/

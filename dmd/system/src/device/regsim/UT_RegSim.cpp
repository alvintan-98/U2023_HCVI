#include <iostream>

#include "rt_common.h"
#include "dmd_addr.h"
#include "dmd_addr_impl.h"
#include "CSCRegSimManager.h"
#include "CSCRegSimDump.h"
#include "CSCWriteEnableBit.h"
#include "CSCRegSimRegister.h"
#include "CSCMessageDriverInterface.h"
//#include "CSCDirect.h"
#include "CSCRegSimPVS.h"
#include "CSCRegSimDPIN96Memory.h"
//last include:
#include "CSCRegSimTest.h"


using namespace std;
using namespace csc;

const csc::UINT32 rwData = 0x12345678;

void UT_RegSim::doTest()
{
    /*
    testIntersectingRegisters();
    return;
    */

	csc::UINT16 module = 0;
	csc::UINT16 slot = 0;
    RegPage page;
    csc::UINT32 oldData;
    csc::UINT32 changeData;
    csc::UINT32 newData;    
    csc::UINT32 retDataCount; 

                     
    changeData = 0x12345678;    

    for(    unsigned int chipType = ChipType_OMNI;
            chipType <= ChipType_BrodCast;
            ++chipType
    )
    {
        for(    unsigned int chipId = ChipId_IC0;
                chipId <= ChipId_BrodCast;
                ++chipId
        )
        {                
            RegSimManager::GetPage( (ChipType)chipType, (ChipId)chipId, page );
                        
            for(    RegisterDesc* pCur = &datamap[0];
                    pCur < &datamap[NUM_RtAddress]; 
                    ++pCur
            )
            {
                //This code is commented to check weather error cases are processed correctly
                if( false == RegSimManager::isSectionPageMatches( pCur->section, page ) )
                {
                    continue;
                } 
                
                for(    unsigned short offset = 0;
                        offset < pCur->size;//the last iteration should be incorrect
                        ++offset
                )
                {
                    csc::UINT32 ch = INVALID_CHANNEL_NUMBER;
                    bool hasChannel = ( 0x1 & pCur->chnl );
                    if( true == hasChannel )
                    {
                        ch = 0; 
                    }
                    
                    for(    ;
                            ( false == hasChannel ) || 96 > ch;
                            ++ch )
                    {
                        //set channel
                        if( true == hasChannel )
                        {
//TODO: review                            m_regSimMgr.actionChReg(false, module * MAX_SLOT_INDEX + slot, ch );
                        }
                        
                        unsigned int status = 0;
                        oldData = 0;
                        retDataCount = m_regSimMgr.read( module, slot, pCur->address + (offset << 2), &oldData, 1, page );                        
                        if( 1 != retDataCount ) 
                        {
                            status |= ReadFail;                            
                        }
                        
                        //>>bitfield data masking should be done manually here, in Device layer it is done before calling register write function
                        csc::UINT32 maskedChangeData;
                        m_regSimMgr.shiftRegisterData( pCur->name, changeData, maskedChangeData );
                        //<<
                        
                        retDataCount = m_regSimMgr.write( module, slot, pCur->address + (offset << 2), &maskedChangeData, 1, page );
                        if( 1 != retDataCount ) 
                        {
                            status |= WriteFail;                            
                        }
                              
                        newData = 0;
                        retDataCount = m_regSimMgr.read( module, slot, pCur->address + (offset << 2), &newData, 1, page );
                        if( 1 != retDataCount ) 
                        {
                            status |= DoubleReadFail;
                        }
                        
                        judgeResults( 
                                pCur,
                                module,
                                slot,
                                page,
                                ch,
                                offset,
                                oldData, 
                                maskedChangeData, 
                                newData,
                                status
                            );
                            
                        if( false == hasChannel )
                        {
                            break;
                        }  

//This is done to test offset intersections
break;
                    }
                }
//return;                
            }
return;           
        }            
//break;        
    }
}

void UT_RegSim::judgeResults( 
    RegisterDesc* pDesc,
    csc::UINT16 module,
	csc::UINT16 slot,
    RegPage page,
    csc::UINT32 channel,
    csc::UINT32 offset,
    csc::UINT32 oldData, 
    csc::UINT32 changeData, 
    csc::UINT32 newData,
    unsigned int status
)
{
    int errorNum = -1;
    Register* pReg = 0;
while( true )
{    
    if( false == RegSimManager::isSectionPageMatches( pDesc->section, page ) )
    {
        errorNum = 0;
    }  
    else
    {   
        if( ( status & ReadFail ) && false == ( status & DoubleReadFail )
            || ( status & DoubleReadFail ) && false == ( status & ReadFail )
        )
        {
            //inconsistent reading error
            errorNum = 1;                
        }
        else
        {
            csc::UINT16 boardID;
            
            m_regSimMgr.getBoardID(
                module,
                slot,
                boardID );

            std::vector<short> channelList;
            channelList.push_back( (short) channel );
            
            bool isValid;
            csc::UINT32 regAddrOffset;
            std::vector<short> invalidChannelList;
/*//TODO: review              
            isValid = m_regSimMgr.getRegister(
                                    boardID,
                                    page,
                                    pDesc->address + (offset << 2),
                                    //1,
                                    channelList,
                                    pReg,
                                    regAddrOffset,
                                    invalidChannelList
                                );
*/                                
            if( false == isValid )
            {
                //Register get error
                errorNum = 2;
                pReg = 0;
            }
            else
            {
                //che the register name equality
                std::string originalName(pDesc->name);
                std::string destName( pReg->getAttribute().getDescExt().name );
                
                if( originalName != destName )
                {
                    //cout << "ERROR - Intersecting Registers: originalName=" << originalName << " destName=" << destName << endl;
                    if( (offset << 2) == (regAddrOffset << 2) )
                    {
                        //register offset error
                        errorNum = 3;
                    }
                    else
                    {
                        /*
                        if( false == pReg->hasParent() )
                        {
                            //register offset error
                            errorNum = 15;
                            break;
                        }
                        else
                        */
                        {
                            if( originalName != pReg->m_pParentRegister->getAttribute().getDescExt().name )
                            {
                                errorNum = 16;
                            }
                        }
                    }
                    
                    //break;
                }
                
                if( pDesc->chnl && 0 != invalidChannelList.size()
                    || pDesc->chnl && (short)channel != pReg->getQualChannels()[0] )
                {
                    //invalidChannelList processing error
                    errorNum = 4;
                }
                else
                {
                    //csc::UINT32 maskedChangeData = changeData & (csc::UINT32)pDesc->mask;                    
                    //csc::UINT32 tempChangeData = maskedChangeData;
                    pReg->removeWriteEnablingBits( changeData );
                    
                    if( 0 == status )
                    {
                        //review Write enabling ibts removal
                        if( true == pReg->hasWriteEnableBits() )
                        {
                            if( changeData != newData )
                            {
                                //write enabling bits removal
                                errorNum = 5;
                            } 
                            else 
                            {
                                //no error
                                errorNum = 0;
                            }                            
                        }
                        else
                        {
                            if( changeData != newData )
                            {
                                //new data is not match to change data
                                errorNum = 6;
                            }
                            else
                            {
                                //no error
                                errorNum = 0;
                            }
                        }
                    }
                    else//any error(s)
                    {
                        if( ReadFail & status  )
                        {
                            if( 1 == pDesc->size )
                            {
                                if( 0x1 & pDesc->w_only )
                                {
                                    //no error
                                    errorNum = 0;
                                }
                                else
                                {
                                    //single word reading error
                                    errorNum = 7;
                                }
                            }
                            else//burst
                            {
                                if( 0x1 & pDesc->w_only || 0x1 & pDesc->noburstread )
                                {
                                    //no error
                                    errorNum = 0;
                                }
                                else
                                {
                                    //burst word reading error
                                    errorNum = 8;
                                }
                            }                            
                        }
                        else if( WriteFail & status )
                        {
                            if( 1 == pDesc->size )
                            {
                                if( 0x1 & pDesc->r_only )
                                {
                                    //no error
                                    errorNum = 0;
                                }
                                else
                                {
                                    //single word writing error
                                    errorNum = 10;
                                }
                            }
                            else//nurst
                            {
                                if( 0x1 & pDesc->r_only || 0x1 & pDesc->noburstwrite )
                                {
                                    //no error
                                    errorNum = 0;
                                }
                                else
                                {
                                    //burst word writing error
                                    errorNum = 11;
                                }
                            }                            
                        }
                        else
                        {
                            //unknown double reading error
                            errorNum = 13;
                        }
                    }                    
                }
            }
        }
    }
    
    break;
} 
    if( 0 == errorNum )
    {
        //cout << "PASS" << endl;
    }
    else
    {
        RegisterDescExt descExt( *pDesc );
        cout << "FAIL >>>"
            << " module=" << module
            << " slot=" << module
            << " page=0x" << hex << page << dec
            << " channel=" << channel << dec
            << " offset=" << offset                    
            << " oldData=0x" << hex << oldData << dec
            << " changeData=0x" << hex <<changeData << dec
            << " newData=0x" << hex << newData << dec
            << " mask=0x" << hex << pDesc->mask << dec
            << endl;

        if( 0 != pReg )
        {
            cout << "FOUND REGISTER: " 
                << (*pReg)
                << endl;
        }
        
        switch(errorNum)
        {
        case 1:
            cout << "INCONSISTENT READING ERROR" << endl;
            break;
        case 2:
            cout << "REGISTER GET ERROR" << endl;
            break;
        case 3:
            cout << "REGISTER OFFSET ERROR" << endl;
            break;
        case 4:
            cout << "INVALIDCHANNELLIST PROCESSING ERROR" << endl;
            break;
        case 5:
            cout << "WRITE ENABLING BITS REMOVAL" << endl;
            break;
        case 6:
            cout << "NEW DATA IS NOT MATCH TO CHANGE DATA" << endl;
            break;
        case 7:
            cout << "SINGLE WORD READING ERROR" << endl;
            break;
        case 8:
            cout << "BURST WORD READING ERROR" << endl;
            break;
        case 9:
            cout << "UNKNOWN BURST READING ERROR" << endl;
            break;
        case 10:
            cout << "SINGLE WORD WRITING ERROR" << endl;
            break;
        case 11:
            cout << "BURST WORD WRITING ERROR" << endl;
            break;
        case 12:
            cout << "UNKNOWN WRITING ERROR" << endl;
            break;
        case 13:
            cout << "UNKNOWN DOUBLE READING ERROR" << endl;
            break;
        case 14:
            cout << "UNKNOW SINGLE WORD READING ERROR" << endl;
            break;            
        case 15:
            cout << "SHOULD HAVE PARRENT" << endl;
            break;            
        case 16:
            cout << "INVALID PARRENT" << endl;
            break;            
            
        default:
            cout << "DESIGNING ISSUE" << endl;
            break;        
        }
      
        cout << descExt << endl
            << "<<<" 
            << endl;
    }
}

void UT_RegSim::testIntersectingRegisters()
{
	csc::UINT16 module = 0;
	csc::UINT16 slot = 0;
    RegPage page;
    csc::UINT32 dataSize = 8;
    csc::UINT32 changeData[dataSize];
    csc::UINT32 newData[dataSize]; 
    csc::UINT32 retDataCount; 
    csc::UINT32 offset = 0;    
    //unsigned int status = 0;

                     
    RegisterDesc* pCur = &datamap[(unsigned int)R_PG_ANC_BSY_CLCT];
        
    //bitfield data masking should be done manually here, in Device layer it is done before calling register write function
    csc::UINT32 maskedChangeData;
    m_regSimMgr.shiftRegisterData( pCur->name, rwData, maskedChangeData );    
    //prepare new data
    for(    offset = 0;
            offset <  dataSize;
            ++offset 
    )
    {
        changeData[ offset ] = maskedChangeData;
    }


//    csc::UINT32 ch = 0;
//TODO: review    m_regSimMgr.actionChReg(false, 0, ch );
    
    module = 0;
    slot = 0;
    page = Page_Omni_0;

    offset = 0;
    dataSize = 1;
    
    retDataCount = m_regSimMgr.write( module, slot, pCur->address + (offset << 2), &changeData[0], dataSize, page );
    if( dataSize != retDataCount ) 
    {
        cout << "ERROR 1"<< endl;                        
    }     
    
    offset = 0;
    retDataCount = m_regSimMgr.read( module, slot, pCur->address + (offset << 2), &newData[0], dataSize, page );                        
    if( dataSize != retDataCount ) 
    {
        cout << "ERROR 2"<< endl;                        
    } 
    
    if ( 0 != memcmp( &changeData[0], &newData[0], dataSize * 4 ) )
    {
        cout << "ERROR Omni0"<< endl;
    }
    
    page = Page_Omni_1;
    offset = 0;
    retDataCount = m_regSimMgr.write( module, slot, pCur->address + (offset << 2), &changeData[0], dataSize, page );
    if( dataSize != retDataCount ) 
    {
        cout << "ERROR 3"<< endl;                        
    }     
    
    offset = 0;
    retDataCount = m_regSimMgr.read( module, slot, pCur->address + (offset << 2), &newData[0], dataSize, page );                        
    if( dataSize != retDataCount ) 
    {
        cout << "ERROR 4"<< endl;                        
    } 
    
    if ( 0 != memcmp( &changeData[0], &newData[0], dataSize * 4 ) )
    {
        cout << "ERROR Omni1"<< endl;
    }    

    //>>zeroize PG_ANC_BSY_CLCT by its subregisters
    offset = 0;    
    csc::UINT32 dataZero = 0;
    pCur = &datamap[(unsigned int)R_PG_ANC_BSY_STRT];
    dataSize = 1;
    retDataCount = m_regSimMgr.write( module, slot, pCur->address, &dataZero, dataSize, page );
    if( dataSize != retDataCount ) 
    {
        cout << "ERROR 5"<< endl;                        
    } 
    pCur = &datamap[(unsigned int)R_PG_ANC_BSY_END];
    retDataCount = m_regSimMgr.write( module, slot, pCur->address, &dataZero, dataSize, page );
    if( dataSize != retDataCount ) 
    {
        cout << "ERROR 6"<< endl;                        
    } 
    pCur = &datamap[(unsigned int)R_PG_ANC_BSY_DEL];
    retDataCount = m_regSimMgr.write( module, slot, pCur->address, &dataZero, dataSize, page );
    if( dataSize != retDataCount ) 
    {
        cout << "ERROR 7"<< endl;                        
    } 
    pCur = &datamap[(unsigned int)R_PG_ANC_BSY_BACK_DEL];
    retDataCount = m_regSimMgr.write( module, slot, pCur->address, &dataZero, dataSize, page );
    if( dataSize != retDataCount ) 
    {
        cout << "ERROR 8"<< endl;
    } 
    pCur = &datamap[(unsigned int)R_PG_ANC_BSY_IN_DEL];
    retDataCount = m_regSimMgr.write( module, slot, pCur->address, &dataZero, dataSize, page );
    if( dataSize != retDataCount ) 
    {
        cout << "ERROR 9"<< endl;
    } 
    pCur = &datamap[(unsigned int)R_PG_ANC_BSY_BACK_OUT_DEL];
    retDataCount = m_regSimMgr.write( module, slot, pCur->address, &dataZero, dataSize, page );
    if( dataSize != retDataCount ) 
    {
        cout << "ERROR 10"<< endl;
    } 
    pCur = &datamap[(unsigned int)R_PG_ANC_BSY_OUT_REG];
    retDataCount = m_regSimMgr.write( module, slot, pCur->address, &dataZero, dataSize, page );
    if( dataSize != retDataCount ) 
    {
        cout << "ERROR 11"<< endl;
    } 
    //<<

    //read PG_ANC_BSY_CLCT 
    pCur = &datamap[(unsigned int)R_PG_ANC_BSY_CLCT];
    offset = 0;
    retDataCount = m_regSimMgr.read( module, slot, pCur->address, &newData[0], dataSize, page );                        
    if( dataSize != retDataCount ) 
    {
        cout << "ERROR" << endl;
    }    
    
    memset( &changeData[0], 0, dataSize * 4 );
    if ( 0 != memcmp( &changeData[0], &newData[0], dataSize * 4 ) )
    {
        cout << "ERROR Zeroize subregisters"<< endl;
    }  
}

#if 0
void testPageWrite()
{
    CSCDirect* pDirect = CSCDirect::getInstance();
    bool status;
    
    csc::UINT32 addr;
    unsigned long page;
    unsigned long value;
    unsigned long readValue;
    
    addr = 150 << 4;
    
    //>>Read from C, D, E, F pages
    page = 0xC;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status=" << ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl;
        
    page = 0xD;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl;      
        
    page = 0xE;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl;           
    page = 0xF;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl; 
   //<<
      
    page = 0xC;   
    value = readValue + 1;
    status = pDirect->write(0, 0, addr, value, page );
    cout << "WRITE"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " value=0x" << hex << value << dec 
        << " page=0x" << hex << page << dec 
        << endl;

    //>>Read from C, D, E, F pages
    page = 0xC;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl;
        
    page = 0xD;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl;      
        
    page = 0xE;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl;          

    page = 0xF;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl; 
    //<<   

    addr = 190 << 4;        
    page = 0x4;      
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl; 
        
    page = 0xE;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl;         

    page = 0x0;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl; 

    page = 0x8;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl; 
        
    value = readValue + 1;
    page = 0x4;  
    status = pDirect->write(0, 0, addr, value, page );
    cout << "WRITE"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " value=0x" << hex << value << dec 
        << " page=0x" << hex << page << dec 
        << endl;
        
    page = 0x4;      
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl; 
        
    page = 0xE;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl;         
        
    page = 0x0;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl; 

    page = 0x8;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl;    


    //>>Read 
    addr = 0x200 << 2;
    page = 0x10;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl;
        
    page = 0x14;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl;      
        
    page = 0x18;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl;          
    //<<  

    cout << endl;          
    value = readValue + 1;
    page = 0x11;  
    status = pDirect->write(0, 0, addr, value, page );
    cout << "WRITE"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " value=0x" << hex << value << dec 
        << " page=0x" << hex << page << dec 
        << endl;    
    cout << endl;  

    //>>Read 
    addr = 0x200 << 2;
    page = 0x10;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl;
        
    page = 0x14;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl;      
        
    page = 0x18;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl;

    page = 0x8;
    status = pDirect->read(0, 0, addr, readValue, page );
    cout << "READ"
        << " status="<< ( status ?  "TRUE" : "FALSE") 
        << " addr=0x" << hex << addr << dec 
        << " readValue=0x" << hex << readValue << dec 
        << " page=0x" << hex << page << dec 
        << endl;         
    //<<      
}

#endif
int main()
{
    RegSimManager&  mgr = RegSimManager::getInstance();  
    mgr.RegisterBoard(
        csc::keInstrumentType_DPin96
        , 0
        , 0
    );
    return 0;
/*
//>>for debugging    
    mgr.printAllRegisters();

    csc::UINT32 readData[8] = {0};    
    csc::UINT32 data = 0xFFFF;
    RegPage regPage = Page_Omni_0;
    
    mgr.write( 
        0   //module
        , 0 //slot
        , A_PG_SF_STRT
        , &data    //data
        , 1 //data count
        , regPage
    );

    mgr.read( 
        0   //module
        , 0 //slot
        , A_PG_SF_STRT
        , &readData[0]
        , 1 //data count
        , regPage
    );     
    cout << "PG_SF_STRT =0x" << std::hex << readData[0] << std::dec << endl;
    
    mgr.read( 
        0   //module
        , 0 //slot
        , A_PG_SF_END
        , &readData[0]
        , 1 //data count
        , regPage
    ); 
    
    cout << "PG_SF_END =0x" << std::hex << readData[0] << std::dec << endl;
   
    mgr.write( 
        0   //module
        , 0 //slot
        , A_PG_SF_OUT_REG
        , &data    //data
        , 1 //data count
        , regPage
    );    
    
    mgr.read( 
        0   //module
        , 0 //slot
        , A_PG_SF_OUT_REG
        , &readData[0]
        , 1 //data count
        , regPage
    ); 
        
    cout << "PG_SF_OUT_REG =0x" << std::hex << readData[0] << std::dec << endl;
    
    mgr.read( 
        0   //module
        , 0 //slot
        , A_PG_SF_CLCT
        , &readData[0]
        , 7 //data count
        , regPage
    );   
    
    
    cout << "data=" << std::hex;
    for(int i = 0; i < 7; ++i )  
    {
        cout << "0x" << *(readData+i) << ", ";
    }
    
    cout << std::dec << endl;
                 
    return 0;
//<<for debugging
*/
    UT_RegSim utRegSim;
    utRegSim.doTest();
    
    //testPageWrite();
    
    return 0;
}


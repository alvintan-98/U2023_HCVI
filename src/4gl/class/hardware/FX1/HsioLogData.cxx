/* ****************************************************************************
   Copyright (C) LTXC 2010.  All rights reserved.      

   File: PinBasedReport.cxx

   Created:  Hayk Hovsepyan

   Purpose: HSIO Pattern and Response log implementation

   Example:

   Performance:

   Bugs:

   Limitations and Side Effects:

   Coding and Maintenance Information:

   History:

   ***************************************************************************** */
#if 1// The code is only for HSIO support(under Linux only)

#include "symtab.hxx"
#include "set"
#include "iosfwd"

//>>Utility function includes
#include <iostream>
#include <streambuf>
//<<

//>>TableDataPrinter.hxx includes
#include <stdio.h>
#include <vector>
#include <deque>
#include <algorithm>
#include <functional>
#include <sstream>
//<<TableDataPrinter.hxx includes

#include <iterator>
#include <map>
#include "HsioLogData.hxx"

/***************************************************/
const char* MODE_DESC[] = {
    "FST" //Store the first 256 symbols
    , "LST"//Store the last 256 symbols
    , "TRG"//Store the next 256 symbols after segment symbol count trigger
    , "XTRG"//Store the next 256 symbols starting with external trigger
};

const char* RX_DATA_MODE_DESC[] = {
    "Fail"
    , "Data"
};

//>>ResponseLogUtil implementation
const char* ResponseLogUtil::dataLogFormatDescription = "\nNote: All data are displayed in hexadecimal format.\n\t\"DMOD\" - displays response log data mode: can be FAIL or DATA:\n\t\t\"Fail\" mode: \"EXP#\" - expected data, \"D#\" - fail data(0 in a bit-position means PASS, 1 - FAIL) \n\t\t\"Data\" mode: \"EXP#\" - none, \"D#\" -  received data\n\t\"MOD\" - displays response log starage mode: can be\n\t\t\"FST\"\n\t\t\tFail mode: store first >=64 fail vectors\n\t\t\tData mode: store the first 256 symbols, \n\t\t\"LST\"\n\t\t\tFail mode: store the last >=64 fail vectors\n\t\t\tData mode: store the last 256 symbols\n\t\t\"TRG\"\n\t\t\tFail mode: store the next >= 64 fail vectors starting at symbol count within segment\n\t\t\tData mode: store the next 256 symbols after segment symbol count trigger\n\t\"TRCNT\" - if TRG is selected in \"MOD\" column, symbol count trigger at which to start data logging\n\t\"ADDR\" - segment address in RX SEQ\n\t\"LENGTH\" - symbol count within a segment\n\t\"RPT\" - segment repeat value\n\t\"DATA\" - is composed of:\n\t\t\"EXP#\" - expected symbol\n\t\t\"D#\" - fail or received symbol. \"*\" indicates comparision with expected data is masked(applicable only to DMOD's Fail mode)";

unsigned int ResponseLogUtil::dmodColumnLength = 4; //fit RX_DATA_MODE_DESC
unsigned int ResponseLogUtil::modColumnLength = 4;  //fit MODE_DESC
unsigned int ResponseLogUtil::trgCountColumnLength = std::max( (unsigned int)strlen( "TRCNT" ), getDecSymbolCount( 0x7FFFFFF ) );//32_to_64_porting
unsigned int ResponseLogUtil::addrColumnLength = std::max( (unsigned int)strlen( "ADDRESS" ), RX_SegOrderAddrConverter::calcDataLength( 0x3FF ) );//32_to_64_porting
unsigned int ResponseLogUtil::lengthColumnLength = std::max( (unsigned int)strlen( "LENGTH" ), getDecSymbolCount( 0xFFFFFFFF ) ) ;//32_to_64_porting
unsigned int ResponseLogUtil::repeatColumnLength = std::max( (unsigned int)strlen( "RPT" ), getDecSymbolCount( 0xFFFF ) );//32_to_64_porting
unsigned int ResponseLogUtil::expColumnLength = 3;//caption "EXP#", max data 0x3FF
unsigned int ResponseLogUtil::dataColumnLength = 4;//caption "D#", max data 0x3FF + "*" ("*" indicates masking of the data)
    
ResponseLogUtil::ResponseLogUtil()
    : m_columnDMOD( "DMOD", ResponseLogUtil::dmodColumnLength )
    , m_columnMOD( "MOD", ResponseLogUtil::modColumnLength )
    , m_trgCountColumn( "TRCNT", ResponseLogUtil::trgCountColumnLength )
    , m_columnSOA( "ADDRESS", ResponseLogUtil::addrColumnLength )     
    , m_columnCNT( "LENGTH", ResponseLogUtil::lengthColumnLength ) 
    , m_columnRPT( "RPT", ResponseLogUtil::repeatColumnLength ) 
    , m_columnDATA( "DATA" )
    , m_pinColumnTemplate( "", UNDEFINED_COLUMN_LENGTH, true )
{
    //WARNING: The Response caption is coupled with ResponseHsioLogData::displayBuffer()
    //modification should be done syncronousely in both places !!! 
    ColumnCaption columnExp0( "EXP0", ResponseLogUtil::expColumnLength );
    ColumnCaption columnExp1( "EXP1", ResponseLogUtil::expColumnLength );
    ColumnCaption columnExp2( "EXP2", ResponseLogUtil::expColumnLength );
    ColumnCaption columnExp3( "EXP3", ResponseLogUtil::expColumnLength );
    
    ColumnCaption columnS0( "D0", ResponseLogUtil::dataColumnLength );
    ColumnCaption columnS1( "D1", ResponseLogUtil::dataColumnLength ); 
    ColumnCaption columnS2( "D2", ResponseLogUtil::dataColumnLength ); 
    ColumnCaption columnS3( "D3", ResponseLogUtil::dataColumnLength );  
    
    m_columnDATA.addSubCaption( columnExp0 );
    m_columnDATA.addSubCaption( columnS0 );

    m_columnDATA.addSubCaption( columnExp1 );
    m_columnDATA.addSubCaption( columnS1 );
    
    m_columnDATA.addSubCaption( columnExp2 );
    m_columnDATA.addSubCaption( columnS2 );    
    
    m_columnDATA.addSubCaption( columnExp3 );
    m_columnDATA.addSubCaption( columnS3 );    
    
    m_pinColumnTemplate.addSubCaption( m_columnDMOD );
    m_pinColumnTemplate.addSubCaption( m_columnMOD );
    m_pinColumnTemplate.addSubCaption( m_trgCountColumn );    
    m_pinColumnTemplate.addSubCaption( m_columnSOA );
    m_pinColumnTemplate.addSubCaption( m_columnCNT );
    m_pinColumnTemplate.addSubCaption( m_columnRPT );
    m_pinColumnTemplate.addSubCaption( m_columnDATA );
    
    m_expConvObjs.reserve( 4 ); 
    m_expConvObjs.push_back( RX_ExpDataConverter( 0 ) );
    m_expConvObjs.push_back( RX_ExpDataConverter( 1 ) );
    m_expConvObjs.push_back( RX_ExpDataConverter( 2 ) );
    m_expConvObjs.push_back( RX_ExpDataConverter( 3 ) );
    
    m_failOrRxDataConvObjs.reserve( 4 );
    m_failOrRxDataConvObjs.push_back( RX_FailOrRxDataConverter( 0 ) );
    m_failOrRxDataConvObjs.push_back( RX_FailOrRxDataConverter( 1 ) );
    m_failOrRxDataConvObjs.push_back( RX_FailOrRxDataConverter( 2 ) );
    m_failOrRxDataConvObjs.push_back( RX_FailOrRxDataConverter( 3 ) );
}

ResponseLogUtil ResponseLogUtil::m_instance;

const ResponseLogUtil& ResponseLogUtil::getInstance()
{
    return m_instance;
}

const ColumnCaption& ResponseLogUtil::buildPinColumnTemplate() const
{
    return m_pinColumnTemplate;
}

const DataConverter& ResponseLogUtil::buildDataMode() const
{
    return m_dmodConv;
}

const DataConverter& ResponseLogUtil::buildMode() const
{
    return m_modConv;
}

const DataConverter& ResponseLogUtil::buildTriggerCount() const
{
    return m_trgCount;
}
 
const DataConverter& ResponseLogUtil::buildSegOrderAddr() const
{
    return m_soaConv;
}

const DataConverter& ResponseLogUtil::buildSymCounter() const
{
    return m_symCntConv;
}

const DataConverter& ResponseLogUtil::buildRepeat() const
{
    return m_rptConv;
}

const DataConverter& ResponseLogUtil::buildExp( unsigned symbolNumber ) const
{
    //will throw exception if symbolNumber is greater then last index
    return m_expConvObjs.at( symbolNumber );
}

const DataConverter& ResponseLogUtil::buildFailOrRxData( unsigned symbolNumber ) const
{
    //will throw exception if symbolNumber is greater then last index
    return m_failOrRxDataConvObjs.at( symbolNumber );
}
//<<ResponseLogUtil implementation

//>>ResponseHsioLogData class
ResponseHsioLogData::ResponseHsioLogData( 
    FILE* pFile
    , const char* pPinGroupStr
    , const char* pStartPosStr
    , const char* pPosCountStr
)
    : PinBasedReport( 
        pFile
        , OUTPUT_PIN    //OUTPUT_PIN is for RX pins
        , pPinGroupStr
        , pStartPosStr
        , pPosCountStr
        , DLOG_INDEX
        , defaultIndexColumn_G
        , ResponseLogUtil::getInstance().buildPinColumnTemplate()
    )
{
}

void ResponseHsioLogData::setRegs()
{
    //>>set index register
    addIndexReg( SDLOGIX );
    //<<
   
    //>>set data registers
    addDataReg( SDLOGDA0 ); //0 position
    addDataReg( SDLOGDA1 ); //1 position
    addDataReg( SDLOGDA2 ); //2 position
    addDataReg( SDLOGDA3 ); //3 position
    addDataReg( SDLOGDA4 ); //4 position    
    addDataReg( SDLOGCTL ); //5 position
    //<<
}

void ResponseHsioLogData::setConverters()
{                                       
    //add data-mode converter
    addConverter( ResponseLogUtil::getInstance().buildDataMode() );
    //add mode converter
    addConverter( ResponseLogUtil::getInstance().buildMode() );
    //add  trigger-count converter
    addConverter( ResponseLogUtil::getInstance().buildTriggerCount() );
    //add  segment-order-address converter
    addConverter( ResponseLogUtil::getInstance().buildSegOrderAddr() );    
    //add symbol-counter converter
    addConverter( ResponseLogUtil::getInstance().buildSymCounter() );
    //add repeat converter
    addConverter( ResponseLogUtil::getInstance().buildRepeat() );
    //add expect-data converter: for symbol 0
    addConverter( ResponseLogUtil::getInstance().buildExp( 0 ) );
    //add Fail or Rx/Capture data converter: for symbol 0
    addConverter( ResponseLogUtil::getInstance().buildFailOrRxData( 0 ) );
    //add expect-data converter: for symbol 1
    addConverter( ResponseLogUtil::getInstance().buildExp( 1 ) );
    //add Fail or Rx/Capture data converter: for symbol 1
    addConverter( ResponseLogUtil::getInstance().buildFailOrRxData( 1 ) );
    //add expect-data converter: for symbol 2
    addConverter( ResponseLogUtil::getInstance().buildExp( 2 ) );
    //add Fail or Rx/Capture data converter: for symbol 2
    addConverter( ResponseLogUtil::getInstance().buildFailOrRxData( 2 ) );
    //add expect-data converter: for symbol 3
    addConverter( ResponseLogUtil::getInstance().buildExp( 3 ) );
    //add Fail or Rx/Capture data converter: for symbol 3
    addConverter( ResponseLogUtil::getInstance().buildFailOrRxData( 3 ) );
}
//<<ResponseHsioLogData class

//>>Implementations of converter classes 
RX_DataModeConverter::RX_DataModeConverter()
    : DataConverter( ResponseLogUtil::dmodColumnLength )
{
}

std::string RX_DataModeConverter::convert( void* pData, unsigned int )const
{
    //process SDLOGCTL register content, position 5 in m_buffer, bits [0:2],
    /*
[31] WE 0 DL_FTC_WE SD_DLOG_TC_WE:
[30:4] R/W 0 DL_FTC SD_DLOG_TC: Symbol count within segment at which to trigger data logging if bits(2:0) = 5. Note: this count must be modulo 4.
[3] WE 0 DL_SM_WE SD_DLOG_STORE_MODE_WE:
[2:0] R/W 0 DL_SM SD_DLOG_STORE_MODE: 
    0: Store the first >=64 fail vectors
    1: Store the last >=64 fail vectors
    2: Store the next >= 64 fail vectors starting at symbol count within segment, bits(30:4)
    3: Store the first 256 symbols
    4: Store the last 256 symbols
    5: Store the next 256 symbols starting at symbol count within segment, bits(30:4)
    6,7: Undefined
    */
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    const char* pDataModeDesc = "";
    unsigned int dataMode = ( buffer[ 5 ] & 0x7 );//last 3 bits
                
    switch( dataMode )
    {
    case 0: case 1: case 2:
        {
            pDataModeDesc = RX_DATA_MODE_DESC[ 0 ];
        }
        break;
    case 3: case 4: case 5:
        {
            pDataModeDesc = RX_DATA_MODE_DESC[ 1 ];
        }
        break;        
    default:
        break;
    }
    
    std::ostringstream oss;        
    oss << std::setw( getDataLength() ) <<  std::left << pDataModeDesc;
    return std::string ( oss.str() );
}

RX_ModeConverter::RX_ModeConverter()
    : DataConverter( ResponseLogUtil::modColumnLength )
{
}

std::string RX_ModeConverter::convert( void* pData, unsigned int )const
{
    //process SDLOGCTL register content, position 5 in m_buffer, bits [0:2], see above
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    const char* pModeDesc = "";
    unsigned int dlogMode = buffer[ 5 ] & 0x7;//last 3 bits        
            
    switch( dlogMode )
    {
    case 0: case 3:
        {
            pModeDesc = MODE_DESC[ 0 ];
        }
        break;
    case 1: case 4:
        {
            pModeDesc = MODE_DESC[ 1 ];
        }
        break; 
    case 2: case 5:
        {
            pModeDesc = MODE_DESC[ 2 ];
        }
        break;                
    default:
        break;
    }
           
    std::ostringstream oss;
    oss << std::setw( getDataLength() ) <<  std::left << pModeDesc;
    return std::string ( oss.str() );    
}

RX_TriggerCountConverter::RX_TriggerCountConverter()
    : DataConverter( ResponseLogUtil::trgCountColumnLength )
{
}

std::string RX_TriggerCountConverter::convert( void* pData, unsigned int )const
{
    //process SDLOGCTL register content, position 5 in m_buffer, bits [0:2], see above
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    //>>display a value under TriggerCount column only if TRG option(value 2 or 5) is selected
    unsigned int storeMode = buffer[ 5 ] & 0x7;//last 3 bits
    if( 2 != storeMode && 5 != storeMode )
    {
        return "";
    }
    //<<
    
    //>>shift 4 bit to left, then get 27 bits
    unsigned int trgCount = ( buffer[ 5 ] >> 4 ) & 0x7FFFFFF;
    //<<
            
    std::ostringstream oss;        
    oss << std::setw( getDataLength() ) <<  std::left << trgCount;
    return std::string ( oss.str() );    
}
 
RX_SegOrderAddrConverter::RX_SegOrderAddrConverter()
    : DataConverter( ResponseLogUtil::addrColumnLength )
{
}

std::string RX_SegOrderAddrConverter::convert( void* pData, unsigned int )const
{
    //process SDLOGDA3 data, position 3 inside m_buffer, bits [0:9], 
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) ); 
     
    unsigned int ramAddr =  buffer[ 3 ] & MASK_10_BIT;
    
    std::ostringstream oss;        
    oss << std::setw( getDataLength() ) <<  std::left << getFormatedData( ramAddr );
    return std::string ( oss.str() );
}

RX_SymCntrConverter::RX_SymCntrConverter()
    : DataConverter( ResponseLogUtil::lengthColumnLength )
{
}

std::string RX_SymCntrConverter::convert( void* pData, unsigned int )const
{
    //process SDLOGDA4 data, position 4, bits [0:31], 
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );   
    unsigned int symbCounter =  buffer[ 4 ];
    
    std::ostringstream oss;        
    oss << std::setw( getDataLength() ) <<  std::left << symbCounter;
    return std::string ( oss.str() );
}

RX_RepeatConverter::RX_RepeatConverter()
    : DataConverter( ResponseLogUtil::repeatColumnLength )
{
}

std::string RX_RepeatConverter::convert( void* pData, unsigned int )const
{
    //process SDLOGDA2 data, position 2, bits [15:31], 
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );   
    
    unsigned int repeatCount = ( buffer[ 2 ] >> 16 );
    std::ostringstream oss;        
    oss << std::setw( getDataLength() ) <<  std::left << repeatCount;
    return std::string ( oss.str() );
}
   
RX_ExpDataConverter::RX_ExpDataConverter( unsigned symbolNum )
    : DataConverter( ResponseLogUtil::expColumnLength )
    , m_symbolNum( symbolNum )
{
    if( m_symbolNum > 3 )
    {
        std::cerr << " Design issue: RX_ExpDataConverter::RX_ExpDataConverter() invalid symbol number: " <<
            m_symbolNum << " " << std::endl;
        
        throw int(-1);
    }
}
    
std::string RX_ExpDataConverter::convert( void* pData, unsigned int )const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );    

    //we should find out whether the data is Fail or Rx/Captured data
    //bool isFailData;   
    switch( buffer[5] & 0x7 )
    {
    case 0: case 1: case 2:
        {
            //isFailData = true;
        }
        break;        
    default:
        //if we have RX/Captured data(or unknown type of data) no expect data will shown
        return "";
    }
            
    unsigned int symbol10Bit;      
     
    switch( m_symbolNum )
    {
    case 0:
        {
            symbol10Bit = ( ( buffer[1] >> 8 ) & MASK_10_BIT );
        }
        break;
    case 1:
        {
            symbol10Bit = ( ( buffer[1] >> ( 8 + 10 ) ) & MASK_10_BIT );
        }
        break;
    case 2:
        {            
            //>>get first 4 bits
            symbol10Bit = ( ( buffer[1] >> ( 8 + 2 * 10 ) ) & 0xF );
            //<<
            
            //>>attach last 6 bits
            symbol10Bit |= ( ( buffer[2] & ( MASK_10_BIT >> 4 ) ) << 4 );
            //<<
        }
        break;
    case 3:
        {
            symbol10Bit = ( buffer[2] >> 6 ) & MASK_10_BIT;
        }
        break;                    
    default:
        break;
    }   
    
    std::ostringstream oss;        
    oss << std::setw( getDataLength() ) <<  std::setfill( '0' ) << std::right << std::hex << symbol10Bit;
    return std::string ( oss.str() );    
}


RX_ExpDataConverter::RX_ExpDataConverter( const RX_ExpDataConverter& obj )
    : DataConverter( ResponseLogUtil::expColumnLength )
    , m_symbolNum( obj.m_symbolNum )
{
}

RX_ExpDataConverter& RX_ExpDataConverter::operator= ( const RX_ExpDataConverter& obj )
{
    m_symbolNum = obj.m_symbolNum;
    return *this;
}
//<<to put into vector container


RX_FailOrRxDataConverter::RX_FailOrRxDataConverter( unsigned symbolNum )
    : DataConverter( ResponseLogUtil::dataColumnLength )
    , m_symbolNum( symbolNum )
{
    if( m_symbolNum > 3 )
    {
        std::cerr << " Design issue: RX_FailOrRxDataConverter::RX_FailOrRxDataConverter() invalid symbol number: " 
        << m_symbolNum << " " <<  std::endl;
        
        throw int(-1);
    }
}

std::string RX_FailOrRxDataConverter::convert( void* pData, unsigned int )const
{
    if( 0 == getDataLength() )
    {
        return "";
    }
    
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );   
    /*
    SDLOGDA0
    r  31 0  FLS_LO                       FAIL_RXDATA_STATUS_LO
    
    SDLOGDA1
    r  7  0  FLS_HI                       FAIL_RXDATA_STATUS_HI
    */    
    unsigned int symbol10Bit;
    
    /*    
    SDLOGDA3
    r  13 10 EXP_MASK
    Bit10:   compare mask for symbol 0
    Bit11:   compare mask for symbol 1
    Bit12:   compare mask for symbol 2
    Bit13:   compare mask for symbol 3
    */    
    bool isMasked = false;
     
    switch( m_symbolNum )
    {
    case 0:
        {
            symbol10Bit = ( buffer[ 0 ] & MASK_10_BIT );
            
            isMasked = ( ( buffer[ 3 ] >> 10 ) & 0x1 );
        }
        break;
    case 1:
        {
            symbol10Bit = ( ( buffer[ 0 ] >> 10 ) & MASK_10_BIT );
            
            isMasked = ( ( buffer[ 3 ] >> 11 ) & 0x1 );
        }
        break;
    case 2:
        {            
            symbol10Bit = ( ( buffer[ 0 ] >> ( 2 * 10 ) ) & MASK_10_BIT );
            
            isMasked = ( ( buffer[ 3 ] >> 12 ) & 0x1 );
        }
        break;
    case 3:
        {       
            //>>get first 2 bits
            symbol10Bit = ( ( buffer[ 0 ] >> ( 3 * 10 ) ) & 0x3 );
            //<<
            
            //>>attach last 8 bits
            symbol10Bit |= ( ( buffer[ 1 ] & ( MASK_10_BIT >> 2 ) ) << 2 );
            //<<
            
            isMasked = ( ( buffer[ 3 ] >> 13 ) & 0x1 );
        }
        break;                    
    default:
        break;
    }       
    
   
    
    std::ostringstream oss;        
    oss << std::setw( getDataLength() - 1 ) <<  std::setfill( '0' ) << std::right << std::hex << symbol10Bit;
     
    //>>add masking symbol if needed
    oss << ( isMasked ? "*" : " " );
    //<<
    
    return std::string ( oss.str() );       
}


RX_FailOrRxDataConverter::RX_FailOrRxDataConverter( const RX_FailOrRxDataConverter& obj )
    : DataConverter( ResponseLogUtil::dataColumnLength )
    , m_symbolNum( obj.m_symbolNum )
{
}

RX_FailOrRxDataConverter& RX_FailOrRxDataConverter::operator= ( const RX_FailOrRxDataConverter& obj )
{
    m_symbolNum = obj.m_symbolNum;
    return *this;
}
//<<to put into vector container 
//<<Implementations of converter classes 
/******************************************************/
//>>Pattern log processing classes
//>>PatternHsioLogData class
PatternHsioLogData::PatternHsioLogData( 
    FILE* pFile
    , const char* pPinGroupStr
    , const char* pStartPosStr
    , const char* pPosCountStr
)
    : PinBasedReport( 
        pFile
        , INPUT_PIN    //INPUT_PIN is for TX pins
        , pPinGroupStr
        , pStartPosStr
        , pPosCountStr
        , PLOG_INDEX
        , defaultIndexColumn_G
        , PatternLogUtil::getInstance().buildPinColumnTemplate()
    )
{    
}

void PatternHsioLogData::setRegs()
{
    //>>set index register
    addIndexReg( SPLOGIX );
    //<<
   
    //>>set data registers
    addDataReg( SPLOGDA0 ); //0 position
    addDataReg( SPLOGDA1 ); //1 position
    addDataReg( SPLOGDA2 ); //2 position
    addDataReg( SPLOGCTL ); //3 position
    //<<
}

void PatternHsioLogData::setConverters( )
{
    //add mode converter
    addConverter( PatternLogUtil::getInstance().buildMode() );
    //add trigger-counter converter
    addConverter( PatternLogUtil::getInstance().buildTrgCnt() );
    //add  segment-order-address converter
    addConverter( PatternLogUtil::getInstance().buildSegOrderAddr() );    
    //add symbol-counter converter
    addConverter( PatternLogUtil::getInstance().buildSymCounter() );
    //add repeat converter
    addConverter( PatternLogUtil::getInstance().buildRepeat() );
    //add Data converter: for symbol 0
    addConverter( PatternLogUtil::getInstance().buildData( 0 ) );
    //add Data converter: for symbol 1
    addConverter( PatternLogUtil::getInstance().buildData( 1 ) );
    //add Data converter: for symbol 2
    addConverter( PatternLogUtil::getInstance().buildData( 2 ) );
    //add Data converter: for symbol 3
    addConverter( PatternLogUtil::getInstance().buildData( 3 ) );          
    //<<add column data converters  
}
//<<PatternHsioLogData class

//>>PatternLogUtil        
const char* PatternLogUtil::patLogFormatDescription = "\nNote: All data are displayed in hexadecimal format.\n\t\"MOD\" - displays pattern log starage mode: can be\n\t\t\"FST\" - store the first 256 symbols\n\t\t\"LST\" - store the last 256 symbols\n\t\t\"TRG\" - store the next 256 symbols after segment symbol count trigger\n\t\t\"XTRG\" - store the next 256 symbols starting with external trigger\n\t\"TRCNT\" - if TRG is selected in \"MOD\" column, symbol count trigger at which to start data logging\n\t\"ADDR\" - address in TX SEQ\n\t\"LENGTH\" - symbol count within a segment\n\t\"RPT\" - segment repeat value\n\t\"DATA\" - data sent to Lapis:\n\t\t\"D#\" - symbol";

const unsigned int PatternLogUtil::modColumnLength = 4;//MTX_MODE_DESC values
const unsigned int PatternLogUtil::trgCountColumnLength = std::max( (unsigned int)strlen( "TRCNT" ), getDecSymbolCount( 0x7FFFFFF ) );//32_to_64_porting
const unsigned int PatternLogUtil::addrColumnLength = std::max( (unsigned int)strlen( "ADDRESS" ), TX_SegOrderAddrConverter::calcDataLength( 0x3FF ) );//32_to_64_porting
const unsigned int PatternLogUtil::countColumnLength = std::max( (unsigned int)strlen( "LENGTH" ), getDecSymbolCount( 0x3FFFFFFF ) );//32_to_64_porting
const unsigned int PatternLogUtil::repeatColumnLength = std::max( (unsigned int)strlen( "RPT" ), getDecSymbolCount( 0xFFFF ) );//32_to_64_porting
const unsigned int PatternLogUtil::dataColumnLength = 3;//max value 0x3FF

PatternLogUtil::PatternLogUtil()
    : m_columnMOD( "MOD", PatternLogUtil::modColumnLength  )
    , m_trgCountColumn( "TRCNT", PatternLogUtil::trgCountColumnLength  )
    , m_columnSOA( "ADDRESS", PatternLogUtil::addrColumnLength )     
    , m_columnCNT( "LENGTH",  PatternLogUtil::countColumnLength ) 
    , m_columnRPT( "RPT", PatternLogUtil::repeatColumnLength ) 
    , m_columnDATA( "DATA" )
    , m_d0Column( "D0", PatternLogUtil::dataColumnLength )
    , m_d1Column( "D1", PatternLogUtil::dataColumnLength )
    , m_d2Column( "D2", PatternLogUtil::dataColumnLength )
    , m_d3Column( "D3", PatternLogUtil::dataColumnLength )
    , m_pinColumnTemplate( "", UNDEFINED_COLUMN_LENGTH, true )
{
    m_columnDATA.addSubCaption( m_d0Column );
    m_columnDATA.addSubCaption( m_d1Column );
    m_columnDATA.addSubCaption( m_d2Column );
    m_columnDATA.addSubCaption( m_d3Column );
    
    m_pinColumnTemplate.addSubCaption( m_columnMOD );
    m_pinColumnTemplate.addSubCaption( m_trgCountColumn );
    m_pinColumnTemplate.addSubCaption( m_columnSOA );
    m_pinColumnTemplate.addSubCaption( m_columnCNT );
    m_pinColumnTemplate.addSubCaption( m_columnRPT );
    m_pinColumnTemplate.addSubCaption( m_columnDATA );
    
    m_dataConvObjs.reserve( 4 );
    m_dataConvObjs.push_back( TX_DataConverter( 0 ) );
    m_dataConvObjs.push_back( TX_DataConverter( 1 ) );
    m_dataConvObjs.push_back( TX_DataConverter( 2 ) );
    m_dataConvObjs.push_back( TX_DataConverter( 3 ) );
        
}

PatternLogUtil PatternLogUtil::m_instance;

const PatternLogUtil& PatternLogUtil::getInstance()
{
    return m_instance;
}

const ColumnCaption& PatternLogUtil::buildPinColumnTemplate() const
{
    return m_pinColumnTemplate;
}

const DataConverter& PatternLogUtil::buildMode() const
{
    return m_modConv;
}

const DataConverter& PatternLogUtil::buildTrgCnt() const
{
    return m_trgCountConverter;
}

const DataConverter& PatternLogUtil::buildSegOrderAddr() const
{
    return m_soaConv;
}

const DataConverter& PatternLogUtil::buildSymCounter() const
{
    return m_symCntConv;
}

const DataConverter& PatternLogUtil::buildRepeat() const
{
    return m_rptConv;
}

const DataConverter& PatternLogUtil::buildData( unsigned symbolNumber ) const
{
    return m_dataConvObjs.at( symbolNumber );
}

//>>TX converter classes
TX_ModeConverter::TX_ModeConverter()
    : DataConverter( PatternLogUtil::modColumnLength )
{
}

std::string TX_ModeConverter::convert( void* pData, unsigned int ) const
{
    //process SPLOGCTL register content, position 3 in m_buffer, bits [0:1],
    /*
    [31] WE 0 PL_SCT_WE SD_PLOG_SCT_WE:
    [30:3] R/W 0 PLSCT SD_PLOG_SCT: 
        Symbol count trigger at which to start data logging (if bits(1:0) = 2). Symbol count trigger must be modulo 4.
    [2] WE 0 PL_STM_WE SD_PLOG_STORE_MODE_WE:
    [1:0] R/W 0 PLSM SD_PLOG_STORE_MODE:
        0: Store the first 256 symbols
        1: Store the last 256 symbols
        2: Store the next 256 symbols after segment symbol count trigger
        3: Store the next 256 symbols starting with external trigger    
    */      
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    const char* pModeDesc = "";
    unsigned int mode = ( buffer[ 3 ] & 0x3 );
    
    if( mode < sizeof( MODE_DESC )/ sizeof( MODE_DESC[ 0 ] ) )
    {
        pModeDesc = MODE_DESC[ mode ];
    }
        
    std::ostringstream oss;        
    oss << std::setw( getDataLength() ) <<  std::left << pModeDesc;
    return std::string ( oss.str() );
}

TX_TriggerCountConverter::TX_TriggerCountConverter()
    : DataConverter( PatternLogUtil::trgCountColumnLength )
{
}

std::string TX_TriggerCountConverter::convert( void* pData, unsigned int ) const
{
    //process SPLOGCTL register content, position 3 in m_buffer, bits [0:1],
    //SPLOGCTL: bits[30,3] Symbol count trigger at which to start data logging
     
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    //>>display a value under TriggerCount column only if TRG option(value 2) is selected
    unsigned int storeMode = buffer[ 3 ] & 0x3;
    if( 2 != storeMode )
    {
        return "";
    }
    //<<
    
    //>>shift 3 bit to left, then get 28 bits    
    unsigned int trgCount = ( ( buffer[ 3 ] >> 3 ) & 0x7FFFFFF );
    //<<
    
        
    std::ostringstream oss;        
    oss << std::setw( getDataLength() ) <<  std::left << trgCount;
    return std::string ( oss.str() );
}

TX_SegOrderAddrConverter::TX_SegOrderAddrConverter()    
    : DataConverter( PatternLogUtil::addrColumnLength )
{
}

std::string TX_SegOrderAddrConverter::convert( void* pData, unsigned int ) const
{
    //SPLOGDA2: bits[15,6] (10 bits)  the segment order address 
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    unsigned int ramAddr = ( ( buffer[ 2 ] >> 6 ) & MASK_10_BIT );
    
    std::ostringstream oss;        
    oss << std::setw( getDataLength() ) <<  std::left << getFormatedData( ramAddr );
    return std::string ( oss.str() );
}    
  
TX_SymCntrConverter::TX_SymCntrConverter()
    : DataConverter( PatternLogUtil::countColumnLength )
{
}

std::string TX_SymCntrConverter::convert( void* pData, unsigned int ) const
{
    //SPLOGDA1: bits[31,8], Lower 24 bits of symbol count
    //SPLOGDA2: buts[5,0], Higher 29 to 24 bits of the symbol count
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) ); 
    
    //>>get lower 24 bits
    unsigned int symCoutnerValue = ( buffer[ 1 ] >> 8 );
    //<<
    
    //>>add first 6 bits of SPLOGDA2 starting from 24th bit
    symCoutnerValue |= ( ( buffer[ 2 ] & 0x3F ) << 24 );
    //<<
    
    std::ostringstream oss;        
    oss << std::setw( getDataLength() ) <<  std::left << symCoutnerValue;
    return std::string ( oss.str() );   
}

TX_RepeatConverter::TX_RepeatConverter()
    : DataConverter( PatternLogUtil::repeatColumnLength )
{
}

std::string TX_RepeatConverter::convert( void* pData, unsigned int ) const
{
    //SPLOGDA2: bits[31,16] (10 bits)  repeat counter
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );       
    
    //>>get last 16 bits
    unsigned int repeatValue = ( buffer[ 2 ] >> 16 );
    //<<
      
    std::ostringstream oss;        
    oss << std::setw( getDataLength() ) <<  std::left << repeatValue;
    return std::string ( oss.str() );          
} 

TX_DataConverter::TX_DataConverter( unsigned symbolNum )
    : DataConverter( PatternLogUtil::dataColumnLength )
    , m_symbolNum( symbolNum )
{
}

std::string TX_DataConverter::convert( void* pData, unsigned int ) const
{
    //process SPLOGDA0 position 0(bits [0:31]) and SPLOGDA1 position 1 (first 10 bits [0:9]) inside m_buffer
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );   
    unsigned int symbol10Bit;     
     
    switch( m_symbolNum )
    {
    case 0:
        {
            symbol10Bit = ( buffer[ 0 ] & MASK_10_BIT );
        }
        break;
    case 1:
        {
            symbol10Bit = ( ( buffer[ 0 ] >> 10 ) & MASK_10_BIT );
        }
        break;
    case 2:
        {            
            symbol10Bit = ( ( buffer[ 0 ] >> ( 2 * 10 ) ) & MASK_10_BIT );
        }
        break;
    case 3:
        {       
            //>>get first 2 bits
            symbol10Bit = ( ( buffer[ 0 ] >> ( 3 * 10 ) ) & 0x3 );
            //<<
            
            //>>attach last 8 bits
            symbol10Bit |= ( ( buffer[ 1 ] & ( MASK_10_BIT >> 2 ) ) << 2 );
            //<<
        }
        break;
    default:
        break;
    }
    
    std::ostringstream oss;        
    oss << std::setw( getDataLength() ) <<  std::setfill( '0' ) << std::right << std::hex << symbol10Bit;
    return std::string( oss.str() );
}
   

TX_DataConverter::TX_DataConverter( const TX_DataConverter& obj )
    : DataConverter( obj )
    , m_symbolNum( obj.m_symbolNum )
{
}

TX_DataConverter& TX_DataConverter::operator= ( const TX_DataConverter& obj )
{
    DataConverter::operator= ( obj );
    m_symbolNum = obj.m_symbolNum;
    return *this;
}
//<<TX converter classes
    
std::string TX_PatternDataConverter::convert( void* pData, unsigned int indexIter ) const
{
    //process Pattern register data inside m_buffer
    //[9:0] - symbol 0, [25:16] -symbol1
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );   
    unsigned int symbol10Bit;  
        
    switch( indexIter )
    {
    case 0:
        {
            symbol10Bit = ( buffer[ 0 ] & MASK_10_BIT );
        }
        break;
    case 1:
        {
            symbol10Bit = ( ( buffer[ 0 ] >> 16 ) & MASK_10_BIT );           
        }
        break;   
    default:
        break;
    }
/*    
//>>for debugging   
        std::cerr << "converted: from=" << std::left << std::hex <<  buffer[ 0 ] << " to=" << symbol10Bit << std::endl;  
//<<for debugging 
*/    
    std::ostringstream oss;        
    oss << std::setw( 3 ) <<  std::setfill( '0' ) << std::right << std::hex << symbol10Bit;
    return std::string( oss.str() );
}

std::string RX_PatternDataConverter::convert( void* pData, unsigned int indexIter )const
{
    //process Pattern register RX data inside m_buffer
    //[9:0] - symbol 0, [10] - mask0, [26] -mask1, [25:16] - symbol1
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );   
    unsigned int symbol10Bit = 0; 
    bool hasMask = false; 
     
    switch( indexIter )
    {
    case 0:
        {
            symbol10Bit = ( buffer[ 0 ] & MASK_10_BIT );
            hasMask = ( ( buffer[ 0 ] >> 10) & 0x01  );
        }
        break;
    case 1:
        {
            symbol10Bit = ( ( buffer[ 0 ] >> 16 ) & MASK_10_BIT );
            hasMask = ( ( buffer[ 0 ] >> 26) & 0x01  );
        }
        break;   
    default:
        {
            std::cerr << "ASSERT: Design issue. Incorrect symbol=" << indexIter << std::endl;
        }
        break;
    }
    
    std::ostringstream oss;   
    oss << std::setw( 3 ) <<  std::setfill( '0' ) << std::right << std::hex << symbol10Bit << ( hasMask ? "*" : " ");
    return std::string( oss.str() );
}
//<<Pattern log processing classes
/******************************************************/
//#endif//#if 0

//>>Hsio SDRAM and BRAM statics
const char* HsioMemoryUtils::reportDescription = "\nNote: All data are displayed in hexadecimal format.\n      '*' after the data means that symbol is masked.";
TX_PatternDataConverter HsioMemoryUtils::txSymbConverter;
RX_PatternDataConverter HsioMemoryUtils::rxSymbConverter;
//<<Hsio SDRAM and BRAM statics
ColumnCaption HsioMemoryUtils::indexColumn = ColumnCaption(
        "IDX"
        , UNDEFINED_COLUMN_LENGTH
        , false //no left border
        , true//to make this column vertical
    );

unsigned int HsioMemoryUtils::pinColumnLength = 4;//max value is 0x3FF + "*"
ColumnCaption HsioMemoryUtils::pinColumnTemplate = ColumnCaption( ""
        , HsioMemoryUtils::pinColumnLength
        , false //no left border
        , true //to make this column vertical
    ); 
                                       
//>>PatternSdramHsioData class implementation
PatternSdramHsioData::PatternSdramHsioData( 
    FILE* pFile
    , const char* pPinGroupStr
    , const char* pStartPosStr
    , const char* pPosCountStr
 )
    : PinBasedReport( 
        pFile
        , BIDIRECT_PIN    
        , pPinGroupStr
        , pStartPosStr
        , pPosCountStr
        , SDRAM_INDEX
        , HsioMemoryUtils::indexColumn
        , HsioMemoryUtils::pinColumnTemplate
        , 2//SDRAM data two symbols are displayed on separate rows with same index value
    )
{
}

void PatternSdramHsioData::setRegs()
{
    //>>set index register
    addIndexReg( SSDRIX );      
    //>>set data registers
    addDataReg( SSDRDA );     
}

void PatternSdramHsioData::setConverters()
{   
    //cast the pinDirectionsVector to vector
    const std::vector< ev_RTLS_pin_direction >& pinDirs = getPinDirections();
    std::vector< ev_RTLS_pin_direction >::const_iterator iter;
    for(    iter = pinDirs.begin();
            iter != pinDirs.end();
            ++iter 
    )
    {
        if( INPUT_PIN == *iter )
        {
            addConverter( HsioMemoryUtils::txSymbConverter );
        }
        else//if( OUPUT_PIN == *iter )
        {
            addConverter( HsioMemoryUtils::rxSymbConverter );
        }
    }
}
//<<PatternSdramHsioData class implementation


//>>PatternTxBramHsioData class implementation
PatternTxBramHsioData::PatternTxBramHsioData( 
    FILE* pFile
    , const char* pPinGroupStr
    , const char* pStartPosStr
    , const char* pPosCountStr
 )
    : PinBasedReport( 
        pFile
        , INPUT_PIN    
        , pPinGroupStr
        , pStartPosStr
        , pPosCountStr
        , BRAM_INDEX
        , HsioMemoryUtils::indexColumn
        , HsioMemoryUtils::pinColumnTemplate
        , 2//BRAM data two symbols are displayed on separate rows with same index value
    )
{
}

void PatternTxBramHsioData::setRegs()
{
    //>>set index register
    addIndexReg( STXBRIX);      
    //>>set data registers
    addDataReg( STXBRD );     
}

void PatternTxBramHsioData::setConverters()
{    
    unsigned int i;
    unsigned int count = getPinCount();
    for(    i = 0;
            i < count;
            ++i
    )
    {        
        addConverter( HsioMemoryUtils::txSymbConverter );          
    }    
}
//<<PatternTxBramHsioData class implementation

//>>PatternRxBramHsioData class implementation
PatternRxBramHsioData::PatternRxBramHsioData( 
    FILE* pFile
    , const char* pPinGroupStr
    , const char* pStartPosStr
    , const char* pPosCountStr
 )
    : PinBasedReport( 
        pFile
        , OUTPUT_PIN    
        , pPinGroupStr
        , pStartPosStr
        , pPosCountStr
        , BRAM_INDEX
        , HsioMemoryUtils::indexColumn
        , HsioMemoryUtils::pinColumnTemplate
        , 2//BRAM data two symbols are displayed on separate rows with same index value
    )
{
}

void PatternRxBramHsioData::setRegs()
{
    //>>set index register
    addIndexReg( SRXBRIX);      
    //>>set data registers
    addDataReg( SRXBRD );     
}

void PatternRxBramHsioData::setConverters()
{   
    unsigned int i;
    unsigned int count = getPinCount();
    for(    i = 0;
            i < count;
            ++i
    )
    {        
        addConverter( HsioMemoryUtils::rxSymbConverter );          
    }
}
//<<PatternTxBramHsioData class implementation
#endif//#if !defined ( sun4 )// The code is only for HSIO support(under Linux only)

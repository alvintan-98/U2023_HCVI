#if 1// The code is only for HSIO support(under Linux only)

#include "BaseSharedObject.hxx"
#include "symtab.hxx"
#include "array_typedefs.hxx"
#include "Chrptr1dArray.hxx"
#include "SiteSegmentMap.hxx"
#include "set"
#include "iosfwd"
#include "PinType.hxx"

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
#include "HsioSequencerData.hxx"


/*****************************************************************/
const char* SRC_SEL_DESC[] = {
      "BRAM"
    , "PRBS"
    , "TOGGLE"
    , "ONEs"
    , "ZEROs"
    , "K28.5"
    , "SDRAM"
};

const char* RX_TRACK_MODE_DESC[] = {
/*From description of SRXSADA
SD_RX_TRACK:
This attribute determines the tracking mode for
each segment.

0x0:   Freeze
0x1:   Load Offset
0x2:   Track Self
0x3:   Track Master
0x4:   Track Self/Master
*/
    "Freeze"
    , "Unsupported" //"Load Offset" is not supported
    , "Self"
    , "Unsupported" //"Track Master" is not supported
    , "Unsupported" //"Track Self/Master" is not supported
};
//>>HsioSequencerUtil class implementation
//32_to_64_porting
const unsigned int HsioSequencerUtil::repeatColumnMaxLength = std::max( (unsigned int)strlen( "RPT" ), getDecSymbolCount( 0xFFFF ) );//max value is 0xFFFF
const unsigned int HsioSequencerUtil::lastColumnMaxLength = 4;//caption is "LAST", column value: boolean TR for True or empty space for False
const unsigned int HsioSequencerUtil::dataAddrColumnMaxLength = std::max( (unsigned int)strlen( "ADDRESS" ), AddressConverter::calcDataLength( 0xFFFFFFFF )  );//max value is 0xFFFFFFFF
const unsigned int HsioSequencerUtil::lengthColumnMaxLength = std::max( (unsigned int)strlen( "LENGTH" ), getDecSymbolCount( 0xFFFFFFFF ) );//caption name "", max value 
const unsigned int HsioSequencerUtil::plColumnMaxLength = 2;//caption is "PL", column value: boolean TR for True or empty space for False
const unsigned int HsioSequencerUtil::reColumnMaxLength = getDecSymbolCount( 0xFF );//caption is "RE", column value: decimation value if enabled otherwise "F"; decimation value is stored in STREPDECRT
const unsigned int HsioSequencerUtil::jeColumnMaxLength = 2;//caption is "JE", column value: boolean TR for True or empty space for False
const unsigned int HsioSequencerUtil::oobColumnMaxLength = 3;//caption is "OOB", column value: boolean TR for True or empty space for False
const unsigned int HsioSequencerUtil::srcColumnMaxLength = 6;//value: one of SRC_SEL_DESC strings, the max string is 6 symbils: "PRBS" + "32"|...
const unsigned int HsioSequencerUtil::rxDeColumnMaxLength = getDecSymbolCount( 0xFF );//caption is "DE", column value: decimation value if enabled otherwise "F"; decimation value is stored in SRREPDECRT
const unsigned int HsioSequencerUtil::rxDlColumnMaxLength = 2;//caption is "DL", column value: boolean TR for True or empty space for False
const unsigned int HsioSequencerUtil::rxSsColumnMaxLength = 2;//caption is "SS", column value: boolean TR for True or empty space for False
const unsigned int HsioSequencerUtil::rxMsColumnMaxLength = 2;//caption is "MS", column value: boolean TR for True or empty space for False
const unsigned int HsioSequencerUtil::rxCaColumnMaxLength = 2;//caption is "CA", column value: boolean TR for True or empty space for False
const unsigned int HsioSequencerUtil::rxTrackColumnMaxLength = std::max( strlen( "TRACK" ), strlen( "Unsupported" ) );//see RX_TRACK_MODE_DESC

//>>sequencer converters    
const SeqRepeatConverter HsioSequencerUtil::repeatConverter;
const SeqLastConverter HsioSequencerUtil::lastConverter;
const SeqAddressConverter HsioSequencerUtil::addressConverter;
const SeqLengthConverter HsioSequencerUtil::lengthConverter;    
const SeqPlConverter HsioSequencerUtil::plConverter;  
const SeqReConverter HsioSequencerUtil::reConverter; 
const SeqJeConverter HsioSequencerUtil::jeConverter; 
const SeqOobConverter HsioSequencerUtil::oobConverter; 
const SeqTxSrcConverter HsioSequencerUtil::txSrcConverter; 
//<<sequencer converters  
  
const RxSeqRepeatConverter HsioSequencerUtil::rxRepeatConverter;
const RxSeqLastConverter HsioSequencerUtil::rxLastConverter;
const RxSeqAddressConverter HsioSequencerUtil::rxAddressConverter;
const RxSeqLengthConverter HsioSequencerUtil::rxLengthConverter;    
const RxSeqDeConverter HsioSequencerUtil::rxSeqDeConverter;
const RxSeqDlConverter HsioSequencerUtil::rxSeqDlConverter;
const RxSeqOobConverter HsioSequencerUtil::rxSeqOobConverter;
const RxSeqSsConverter HsioSequencerUtil::rxSeqSsConverter;
const RxSeqMsConverter HsioSequencerUtil::rxSeqMsConverter;
const RxSeqCaConverter HsioSequencerUtil::rxSeqCaConverter;
const RxSeqSrcConverter HsioSequencerUtil::rxSeqSrcConverter;
const RxTrModeConverter HsioSequencerUtil::rxTrModeConverter;
          
const char* HsioSequencerUtil::booleanTrue = "T";
const char* HsioSequencerUtil::booleanFalse = "F";
const char* HsioSequencerUtil::repeatInfinite = "INF";
const char* HsioSequencerUtil::userKeepAlive = "UKA";
const char* HsioSequencerUtil::halt = "HLT";

const char* HsioSequencerUtil::txSeqFormatDescription = "\nNote: All data are displayed in hexadecimal format, countable data in decimal,\n\tboolean data is shown as \"T\" or \"F\", where \"T\" - true/on/enabled, \"F\" - false/off/disabled.\n\n\tADDRESS: Segment data source address                Attributes: PL  - PatternLog enable\n\tLENGTH : Segment length (in symbol count)                       RE  - Replication value\n\tRPT    : Segment repeat value                                   JE  - Jitter enable\n\t         INF - infinite                                         OOB - Out of band enable\n\t         UKA - user keep alive                                  SRC - Source selection (BRAM, PRBS, TOGGLE, ONEs, ZEROs, K28.5, SDRAM)\n\t         HLT - halt\n\tLAST   : Last segment indicator";

const char* HsioSequencerUtil::rxSeqFormatDescription = "\nNote: All data are displayed in hexadecimal format, countable data in decimal,\n    boolean data is shown as \"T\" or \"F\", where \"T\" - true/on/enabled, \"F\" - false/off/disabled.\n\n    ADDRESS: Segment data source address                Attributes: DL    - Datalog enable\n    LENGTH : Segment length (in symbol count)                       DE    - Decimation value\n    RPT    : Segment repeat value                                   SS    - Sync segment\n             INF - infinite                                         MS    - Match segment\n             UKA - user keep alive                                  CA    - Compare/Acquire enable\n             HLT - halt                                             OOB   - Out of band enable\n    LAST   : Last segment indicator                                 TRACK - Tracking mode (Freeze, Self, Unsupported)\n                                                                    SRC   - Source selection (BRAM, PRBS, TOGGLE, ONEs, ZEROs, K28.5, SDRAM)";


HsioSequencerUtil HsioSequencerUtil::m_instance;
HsioSequencerUtil& HsioSequencerUtil::getInstance()
{
    return m_instance;
}

HsioSequencerUtil::HsioSequencerUtil()
    : m_repeatColumn( "RPT", HsioSequencerUtil::repeatColumnMaxLength )
    , m_lastColumn( "LAST", HsioSequencerUtil::lastColumnMaxLength )
    , m_dataAddrColumn( "ADDRESS", HsioSequencerUtil::dataAddrColumnMaxLength )
    , m_lengthColumn( "LENGTH", HsioSequencerUtil::lengthColumnMaxLength )   
    , m_attributeColumn( "ATTRIBUTES" )
    , m_plColumn( "PL", HsioSequencerUtil::plColumnMaxLength )
    , m_reColumn( "RE", HsioSequencerUtil::reColumnMaxLength )
    , m_jeColumn( "JE", HsioSequencerUtil::jeColumnMaxLength)
    , m_oobColumn( "OOB", HsioSequencerUtil::oobColumnMaxLength )
    , m_srcColumn( "SRC", HsioSequencerUtil::srcColumnMaxLength )
    , m_rxAttrColumn( "ATTRIBUTES" )
    , m_rxDeColumn( "DE", HsioSequencerUtil::rxDeColumnMaxLength )
    , m_rxDlColumn( "DL", HsioSequencerUtil::rxDlColumnMaxLength )
    , m_rxSsColumn( "SS", HsioSequencerUtil::rxSsColumnMaxLength )
    , m_rxMsColumn( "MS", HsioSequencerUtil::rxMsColumnMaxLength )
    , m_rxCaColumn( "CA", HsioSequencerUtil::rxCaColumnMaxLength )
    , m_rxTrackingColumn( "TRACK", HsioSequencerUtil::rxTrackColumnMaxLength )
    , m_txPinColumnTemplate( "", UNDEFINED_COLUMN_LENGTH, true )
    , m_rxPinColumnTemplate( "", UNDEFINED_COLUMN_LENGTH, true )   
{
    m_attributeColumn.addSubCaption( m_plColumn );
    m_attributeColumn.addSubCaption( m_reColumn );
    m_attributeColumn.addSubCaption( m_jeColumn );
    m_attributeColumn.addSubCaption( m_oobColumn );//OOB is common for bot TX and RX sequencers
    m_attributeColumn.addSubCaption( m_srcColumn );//SRC is common for bot TX and RX sequencers
    
    m_rxAttrColumn.addSubCaption( m_rxDlColumn );
    m_rxAttrColumn.addSubCaption( m_rxDeColumn );        
    m_rxAttrColumn.addSubCaption( m_rxSsColumn );
    m_rxAttrColumn.addSubCaption( m_rxMsColumn );
    m_rxAttrColumn.addSubCaption( m_rxCaColumn );
    m_rxAttrColumn.addSubCaption( m_oobColumn );//OOB is common for bot TX and RX sequencers
    m_rxAttrColumn.addSubCaption( m_rxTrackingColumn );
    m_rxAttrColumn.addSubCaption( m_srcColumn );//SRC is common for bot TX and RX sequencers    
    
    //>>create TX pin-column template
    m_txPinColumnTemplate.addSubCaption( m_dataAddrColumn );
    m_txPinColumnTemplate.addSubCaption( m_lengthColumn );
    m_txPinColumnTemplate.addSubCaption( m_repeatColumn );
    m_txPinColumnTemplate.addSubCaption( m_lastColumn );       
    m_txPinColumnTemplate.addSubCaption( m_attributeColumn );
    //<<
    
    //>>create RX pin-column template
    m_rxPinColumnTemplate.addSubCaption( m_dataAddrColumn );
    m_rxPinColumnTemplate.addSubCaption( m_lengthColumn );
    m_rxPinColumnTemplate.addSubCaption( m_repeatColumn );
    m_rxPinColumnTemplate.addSubCaption( m_lastColumn );        
    m_rxPinColumnTemplate.addSubCaption( m_rxAttrColumn );//Only attribute column is different
    //<<
}

const ColumnCaption& HsioSequencerUtil::getTxPinColumnTemplate() const
{
    return m_txPinColumnTemplate;
}

const ColumnCaption& HsioSequencerUtil::getRxPinColumnTemplate() const
{
    return m_rxPinColumnTemplate;
}
//<<HsioSequencerUtil class implementation


//>>converter classes
SeqRepeatConverter::SeqRepeatConverter()
    : DataConverter( HsioSequencerUtil::repeatColumnMaxLength )
{
}
std::string SeqRepeatConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    std::ostringstream oss; 
    //Bits 28-13 of STXSODA register
    unsigned int repeatValue = ( buffer[0] >>13 & 0xFFFF );
    //Bit 11 of STXSODA register
    bool isLast = ( buffer[0] >>11 & 0x1 );
    
    oss << std::setw( getDataLength() ) <<  std::left;    
    //if the segment is the last one and has 0-repeat count then it will repeated infinitely
    if( 0 == repeatValue )
    {
        if( true == isLast )
        {
            oss << HsioSequencerUtil::userKeepAlive;
        }
        else
        {
            oss << HsioSequencerUtil::repeatInfinite;
        }
    }
    else
    {   
        if( true == isLast )
        {
            oss << HsioSequencerUtil::halt;
        }
        else
        {
            oss << repeatValue;
        }
    }
    
    return std::string ( oss.str() );
}

std::string SeqLastConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    //Bit 11 of STXSODA register
    bool isLast = ( buffer[0] >>11 & 0x1 );
    
    std::ostringstream oss;    
    oss << std::setw( HsioSequencerUtil::lastColumnMaxLength ) <<  std::left << ( isLast ? HsioSequencerUtil::booleanTrue : HsioSequencerUtil::booleanFalse );
    return std::string ( oss.str() );
}

SeqAddressConverter::SeqAddressConverter()
    : DataConverter( HsioSequencerUtil::dataAddrColumnMaxLength )
{
}

std::string SeqAddressConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    //Bits [31,0] of STXSPDA register
    unsigned int address = buffer[1];
    
    std::ostringstream oss;    
    oss << std::setw( getDataLength() ) <<  std::left << getFormatedData( address );
    return std::string ( oss.str() );
}

SeqLengthConverter::SeqLengthConverter()
    : DataConverter( HsioSequencerUtil::lengthColumnMaxLength )
{
}

std::string SeqLengthConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    //Bit 31 - 0 of STXSLDA register
    unsigned int length = buffer[2];
    
    std::ostringstream oss;    
    oss << std::setw( getDataLength() ) <<  std::left << length;
    return std::string ( oss.str() );
}

std::string SeqPlConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    //Bit 11 of STXSADA register
    bool isPl = ( ( buffer[3] >> 11 ) & 0x1 );
    
    std::ostringstream oss;    
    oss << std::setw( HsioSequencerUtil::plColumnMaxLength ) <<  std::left << ( isPl ? HsioSequencerUtil::booleanTrue : HsioSequencerUtil::booleanFalse );
    return std::string ( oss.str() );
}

SeqReConverter::SeqReConverter()
    : DataConverter( HsioSequencerUtil::reColumnMaxLength )
{
}

std::string SeqReConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    //Bit 9 of STXSADA register
    bool isRe = ( ( buffer[3] >> 9 ) & 0x1 );
    
    std::ostringstream oss;
    if( false == isRe )
    {
        oss << std::setw( getDataLength() ) << std::left << HsioSequencerUtil::booleanFalse;
    }
    else
    {
        //Bits [7,0] of STREPDECRT register
        unsigned int deValue = buffer[ 5 ] & 0xFF;
        oss << std::setw( getDataLength() ) << std::left << deValue;    
    }
    
    return std::string ( oss.str() );
}

std::string SeqJeConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    //Bit 7 of STXSADA register
    bool isJe = ( ( buffer[3] >> 7 ) & 0x1 );
    
    std::ostringstream oss;    
    oss << std::setw( HsioSequencerUtil::jeColumnMaxLength ) <<  std::left << ( isJe ? HsioSequencerUtil::booleanTrue : HsioSequencerUtil::booleanFalse );
    return std::string ( oss.str() );
}

std::string SeqOobConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    //Bit 0 of STXSADA register
    bool isOob = ( buffer[3] & 0x1 );
    
    std::ostringstream oss;    
    oss << std::setw( HsioSequencerUtil::oobColumnMaxLength ) <<  std::left << ( isOob ? HsioSequencerUtil::booleanTrue : HsioSequencerUtil::booleanFalse );
    return std::string ( oss.str() );
}

std::string SeqTxSrcConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    
    //The STXDSRCDA RAM is added, word4
    //Bits 3-0 of STXDSRCDA register
    unsigned int txSrcSel = ( buffer[4] & 0xF );

    /*
    //Bits [5,2] of STXSADA register
    //unsigned int txSrcSel = ( ( buffer[3] >>2 ) & 0xF );    
    */
    const char* pDesc = "";
    
    if( txSrcSel < ( sizeof( SRC_SEL_DESC ) / sizeof( SRC_SEL_DESC[0] ) ) )
    {
        pDesc = SRC_SEL_DESC[ txSrcSel ];
    }
    
    std::ostringstream oss;    
    oss << std::setw( HsioSequencerUtil::srcColumnMaxLength ) <<  std::left << pDesc;
    return std::string ( oss.str() );
}


RxSeqRepeatConverter::RxSeqRepeatConverter()
    : DataConverter( HsioSequencerUtil::repeatColumnMaxLength )
{
}

std::string RxSeqRepeatConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    std::ostringstream oss; 
    //Bits 28-13 of SRXSODA register
    unsigned int repeatValue = ( buffer[0] >>13 & 0xFFFF );
    //Bit 11 of SRXSODA register
    bool isLast = ( buffer[0] >>11 & 0x1 );
    
    oss << std::setw( getDataLength() ) <<  std::left;    
    //if the segment is the last one and has 0-repeat count then it will repeated infinitely
    if( 0 == repeatValue )
    {
        if( true == isLast )
        {
            oss << HsioSequencerUtil::userKeepAlive;
        }
        else
        {
            oss << HsioSequencerUtil::repeatInfinite;
        }
    }
    else
    {   
        if( true == isLast )
        {
            oss << HsioSequencerUtil::halt;
        }
        else
        {
            oss << repeatValue;
        }
    }
        
    return std::string ( oss.str() );
}

RxSeqLastConverter::RxSeqLastConverter()
    : DataConverter( HsioSequencerUtil::lastColumnMaxLength )
{
}

std::string RxSeqLastConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    //Bit 11 of SRXSODA register
    bool isLast = ( buffer[0] >>11 & 0x1 );
    
    std::ostringstream oss;    
    oss << std::setw( getDataLength() ) <<  std::left << ( isLast ? HsioSequencerUtil::booleanTrue : HsioSequencerUtil::booleanFalse );
    return std::string ( oss.str() );
}

RxSeqAddressConverter::RxSeqAddressConverter()
    : DataConverter( HsioSequencerUtil::dataAddrColumnMaxLength )
{
}

std::string RxSeqAddressConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    //Bits [31,0] of SRXSPDA register
    unsigned int address = buffer[1];
    
    std::ostringstream oss;    
    oss << std::setw( getDataLength() ) <<  std::left << getFormatedData( address );
    return std::string ( oss.str() );
}

RxSeqLengthConverter::RxSeqLengthConverter()
    : DataConverter( HsioSequencerUtil::lengthColumnMaxLength )
{
}

std::string RxSeqLengthConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    //Bits [31,0] of SRXSLDA register
    unsigned int length = buffer[2];
    
    std::ostringstream oss;    
    oss << std::setw( getDataLength() ) <<  std::left << length;
    return std::string ( oss.str() );
}

RxSeqDeConverter::RxSeqDeConverter()
    : DataConverter( HsioSequencerUtil::rxDeColumnMaxLength )
{
} 

std::string RxSeqDeConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    

    //bit 18 of SRXSADA
    bool isDe = ( ( buffer[3] >> 18 ) & 0x1 );
    
    std::ostringstream oss;    
    if( false == isDe )
    {
        oss << std::setw( getDataLength() ) <<  std::left << HsioSequencerUtil::booleanFalse;
    }
    else
    {
        //if enabled, show decimation value from SRREPDECRT, bits [7,0] of word4
        unsigned int decimateValue = buffer[ 4 ] & 0xFF;
        oss << std::setw( getDataLength() ) <<  std::left << decimateValue;
    }
    
    return std::string ( oss.str() );
}   

RxSeqDlConverter::RxSeqDlConverter()
    : DataConverter( HsioSequencerUtil::rxDlColumnMaxLength )
{
}
        
std::string RxSeqDlConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    //bit 16 of SRXSADA
    bool isDl = ( ( buffer[3] >> 16 ) & 0x1 );
    
    std::ostringstream oss;    
    oss << std::setw( getDataLength() ) <<  std::left << ( isDl ? HsioSequencerUtil::booleanTrue : HsioSequencerUtil::booleanFalse );
    return std::string ( oss.str() ); 
}

RxSeqOobConverter::RxSeqOobConverter()
    : DataConverter( HsioSequencerUtil::oobColumnMaxLength )
{
}        

std::string RxSeqOobConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    //bit 14 of SRXSADA
    bool isOob = ( ( buffer[3] >> 14 ) & 0x1 );
    
    std::ostringstream oss;    
    oss << std::setw( getDataLength() ) <<  std::left << ( isOob ? HsioSequencerUtil::booleanTrue : HsioSequencerUtil::booleanFalse );
    return std::string ( oss.str() );
}

RxSeqSsConverter::RxSeqSsConverter()
    : DataConverter( HsioSequencerUtil::rxSsColumnMaxLength )
{
} 
   
std::string RxSeqSsConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    //bit 9 of SRXSADA
    bool isSyncSearch = ( ( buffer[3] >> 9 ) & 0x1 );
    
    std::ostringstream oss;    
    oss << std::setw( getDataLength() ) <<  std::left << ( isSyncSearch ? HsioSequencerUtil::booleanTrue : HsioSequencerUtil::booleanFalse );
    return std::string ( oss.str() );
}

RxSeqMsConverter::RxSeqMsConverter()
    : DataConverter( HsioSequencerUtil::rxMsColumnMaxLength )
{
} 
  
std::string RxSeqMsConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    //bit 7 of SRXSADA
    bool isMatchSearch = ( ( buffer[3] >> 7 ) & 0x1 );
    
    std::ostringstream oss;    
    oss << std::setw( getDataLength() ) <<  std::left << ( isMatchSearch ? HsioSequencerUtil::booleanTrue : HsioSequencerUtil::booleanFalse );
    return std::string ( oss.str() );
}

RxSeqCaConverter::RxSeqCaConverter()
    : DataConverter( HsioSequencerUtil::rxCaColumnMaxLength )
{
} 
  
std::string RxSeqCaConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    //bit 0 of SRXSADA
    bool isCmpAcq = ( buffer[3] & 0x1 );
    
    std::ostringstream oss;    
    oss << std::setw( getDataLength() ) <<  std::left << ( isCmpAcq ? HsioSequencerUtil::booleanTrue : HsioSequencerUtil::booleanFalse );
    return std::string ( oss.str() );
}

RxSeqSrcConverter::RxSeqSrcConverter()
    : DataConverter( HsioSequencerUtil::srcColumnMaxLength )
{
} 

std::string RxSeqSrcConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    
    //Bits [5,2] of SRXSADA register
    unsigned int srcSel = ( ( buffer[3] >> 2 ) & 0xF );
    const char* pDesc = "";
    
    if( srcSel < ( sizeof( SRC_SEL_DESC ) / sizeof( SRC_SEL_DESC[0] ) ) )
    {
        pDesc = SRC_SEL_DESC[ srcSel ];
    }

    std::ostringstream oss;    
    oss << std::setw( getDataLength() ) <<  std::left << pDesc;
    return std::string ( oss.str() );
}

RxTrModeConverter::RxTrModeConverter()
    : DataConverter( HsioSequencerUtil::rxTrackColumnMaxLength )
{
}

std::string RxTrModeConverter::convert( void* pData, unsigned int ) const
{
    const std::vector< unsigned int >& buffer = *( reinterpret_cast< std::vector< unsigned int >* > ( pData ) );
    //bits [20-22] of SRXSADA
    unsigned int mode = ( ( buffer[ 3 ] >> 20 ) & 0x7 ); 
    const char* pDesc = "";
    
    if( mode < sizeof( RX_TRACK_MODE_DESC )/sizeof( RX_TRACK_MODE_DESC[ 0 ] ) )
    {
        pDesc = RX_TRACK_MODE_DESC[ mode ];
    }

    std::ostringstream oss;    
    oss << std::setw( getDataLength() ) <<  std::left << pDesc;
    return std::string ( oss.str() );
}
//<<converter classes

SegDefIdxConverter SegDefIdxConverter::m_instance;
SegDefIdxConverter::SegDefIdxConverter()
{
}

unsigned int SegDefIdxConverter::getIndex( unsigned int data )
{
    //return bits 0-9 of registers STXSODA, SRXSODA:
    return ( data & MASK_10_BIT );
}

TxDataSrcIdxConverter TxDataSrcIdxConverter::m_instance;
TxDataSrcIdxConverter::TxDataSrcIdxConverter()
{
}

unsigned int TxDataSrcIdxConverter::getIndex( unsigned int data )
{
    //return bits 2-5 of register STXSADA:
    //  5  2  DSS      SD_TX_DATA_SRC_SEL
    return ( data >> 2 & 0xF );
}
//<<Implementations of classes derived from the LinkedIndexConverter

//>>HsioTxSequencerData class definition
HsioTxSequencerData::HsioTxSequencerData( 
    FILE* pFile
    , const char* pPinGroupStr
    , const char* pStartPosStr
    , const char* pPosCountStr
)
    : PinBasedReport(
            pFile
            , INPUT_PIN //include only TX pins into the output
            , pPinGroupStr
            , pStartPosStr
            , pPosCountStr            
            , TX_SEQ_INDEX  //maximal number of records
            , defaultIndexColumn_G
            , HsioSequencerUtil::getInstance().getTxPinColumnTemplate()
        )
{
}

void HsioTxSequencerData::setRegs()
{
    //>>TX Segment Order RAM
    m_ramRegisters.addIndexReg( STXSOIX );
    m_ramRegisters.addDataReg( STXSODA );//word0
    //<<TX Segment Order RAM

    //>>TX Segment Pointer RAM
    RamRegisters txSegPointerRam;
    
    txSegPointerRam.addIndexReg( STXSPIX );
    txSegPointerRam.addDataReg( STXSPDA );//word1
    txSegPointerRam.addLinkedIndexConverter( &SegDefIdxConverter::m_instance );
    //<<TX Segment Pointer RAM  
        
    //>>TX Segment Length RAM
    RamRegisters txSegLengthRam;
    
    txSegLengthRam.addIndexReg( STXSLIX );
    txSegLengthRam.addDataReg( STXSLDA );//word2
    txSegLengthRam.addLinkedIndexConverter( &SegDefIdxConverter::m_instance );
    //<<TX Segment Length RAM          
    
    //>>TX Segment Attribute RAM        
    RamRegisters txSegAttrRam;

    txSegAttrRam.addIndexReg( STXSAIX );
    txSegAttrRam.addDataReg( STXSADA );//word3, STREPDECRT is added as word5, see bellow
    
    //>>TX DataSrc RAM
    RamRegisters txDataSrcRam;
    std::vector< RamRegisters > txSrcDataRegs;
    
    txDataSrcRam.addIndexReg( STXDSRCIX );
    txDataSrcRam.addDataReg( STXDSRCDA );//word4    
    txDataSrcRam.addLinkedIndexConverter( &TxDataSrcIdxConverter::m_instance );
    
    txSrcDataRegs.push_back( txDataSrcRam );    
    txSegAttrRam.addDataReg( STREPDECRT );//word5
    txSegAttrRam.addDataReg( STXSADA, txSrcDataRegs );
    //<<TX DataSrc RAM
    
    txSegAttrRam.addLinkedIndexConverter( &SegDefIdxConverter::m_instance );        
    //<<TX Segment Attribute RAM
    
    //>>add Segment Pointer, Segment Length, Segment Attribute RAMs to the STXSODA's SegDef address field(bits[0,9])
    std::vector< RamRegisters > txDataRegs;
    
    txDataRegs.push_back( txSegPointerRam );
    txDataRegs.push_back( txSegLengthRam );
    txDataRegs.push_back( txSegAttrRam );
    m_ramRegisters.addDataReg( STXSODA, txDataRegs );     
    //<<add Segment Pointer, Segment Length, Segment Attribute RAMs to the SRXSODA's SegDef address field(bits[0,9])     
}

void HsioTxSequencerData::setConverters()
{   
    //add Address column(2) data converter
    addConverter( HsioSequencerUtil::addressConverter );

    //add Length column(3) data converter
    addConverter( HsioSequencerUtil::lengthConverter );
            
    //add Repeat column(4) data converter
    addConverter( HsioSequencerUtil::repeatConverter );
    
    //add Last column(5) data converter
    addConverter( HsioSequencerUtil::lastConverter );            
    
    //add PL column(6) data converter
    addConverter( HsioSequencerUtil::plConverter );
    
    //add RE column(7) data converter
    addConverter( HsioSequencerUtil::reConverter );
    
    //add JE column(8) data converter
    addConverter( HsioSequencerUtil::jeConverter );
    
    //add OOB column(9) data converter
    addConverter( HsioSequencerUtil::oobConverter );
    
    //add SRC column(10) data converter
    addConverter( HsioSequencerUtil::txSrcConverter );    
    //<<setup row-printer    
}
//<<HsioTxSequencerData class implementation

/*****************************************************************/
//>>HsioRxSequencerData class definition
HsioRxSequencerData::HsioRxSequencerData( 
    FILE* pFile
    , const char* pPinGroupStr
    , const char* pStartPosStr
    , const char* pPosCountStr
)
    : PinBasedReport(
            pFile
            , OUTPUT_PIN //include only RX pins into the output
            , pPinGroupStr
            , pStartPosStr
            , pPosCountStr            
            , RX_SEQ_INDEX  //maximal number of records
            , defaultIndexColumn_G
            , HsioSequencerUtil::getInstance().getRxPinColumnTemplate()
        )
{
}

void HsioRxSequencerData::setRegs()
{
    //>>RX Segment Order RAM
    m_ramRegisters.addIndexReg( SRXSOIX );
    m_ramRegisters.addDataReg( SRXSODA );//word0
    //<<RX Segment Order RAM

    //>>RX Segment Pointer RAM
    RamRegisters rxSegPointerRam;
    
    rxSegPointerRam.addIndexReg( SRXSPIX );
    rxSegPointerRam.addDataReg( SRXSPDA );//word1
    rxSegPointerRam.addLinkedIndexConverter( &SegDefIdxConverter::m_instance );
    //<<RX Segment Pointer RAM  
        
    //>>RX Segment Length RAM
    RamRegisters rxSegLengthRam;
    
    rxSegLengthRam.addIndexReg( SRXSLIX );
    rxSegLengthRam.addDataReg( SRXSLDA );//word2
    rxSegLengthRam.addLinkedIndexConverter( &SegDefIdxConverter::m_instance );
    //<<RX Segment Length RAM          
    
    //>>RX Segment Attribute RAM
    RamRegisters rxSegAttrRam;

    rxSegAttrRam.addIndexReg( SRXSAIX );
    rxSegAttrRam.addDataReg( SRXSADA );//word3, the SRREPDECRT added as word 4, see bellow
    rxSegAttrRam.addDataReg( SRREPDECRT );//word4, RX decimation register
    rxSegAttrRam.addLinkedIndexConverter( &SegDefIdxConverter::m_instance );
    //<<RX Segment Attribute RAM
    
    //>>add Segment Pointer, Segment Length, Segment Attribute RAMs to the SRXSODA's SegDef address field(bits[0,9])
    std::vector< RamRegisters > rxDataRegs;
    
    rxDataRegs.push_back( rxSegPointerRam );
    rxDataRegs.push_back( rxSegLengthRam );
    rxDataRegs.push_back( rxSegAttrRam );
    m_ramRegisters.addDataReg( SRXSODA, rxDataRegs );     
    //<<add Segment Pointer, Segment Length, Segment Attribute RAMs to the SRXSODA's SegDef address field(bits[0,9]) 
}

void HsioRxSequencerData::setConverters()
{   
    //add Repeat column(2) data converter
    addConverter( HsioSequencerUtil::rxAddressConverter );
    
    //add Last column(3) data converter
    addConverter( HsioSequencerUtil::rxLengthConverter );
    
    //add Address column(4) data converter
    addConverter( HsioSequencerUtil::rxRepeatConverter );
    
    //add Length column(5) data converter
    addConverter( HsioSequencerUtil::rxLastConverter );

    //add DL column(6) data converter
    addConverter( HsioSequencerUtil::rxSeqDlConverter );
    
    //add DE column(7) data converter
    addConverter( HsioSequencerUtil::rxSeqDeConverter );       
               
    //add SS column(8) data converter
    addConverter( HsioSequencerUtil::rxSeqSsConverter );
    
    //add MK column(9) data converter
    addConverter( HsioSequencerUtil::rxSeqMsConverter );
    
    //add CA column(10) data converter
    addConverter( HsioSequencerUtil::rxSeqCaConverter );
    
    //add OOB column(11) data converter
    addConverter( HsioSequencerUtil::rxSeqOobConverter );
    
    //add Tracking Mode column(12) data converter
    addConverter( HsioSequencerUtil::rxTrModeConverter );    
    
    //add SRC column(13) data converter
    addConverter( HsioSequencerUtil::rxSeqSrcConverter );
    //<<setup row-printer      
}
//<<HsioRxSequencerData class implementation
#endif//#if !defined ( sun4 )// The code is only for HSIO support(under Linux only)

/* ****************************************************************************
   Copyright (C) LTXC 2010.  All rights reserved.      

   File: PinBasedReport.cxx

   Created:  Hayk Hovsepyan

   Purpose: The file contain class-implementation for pin-based reports

   Example:

   Performance:

   Bugs:

   Limitations and Side Effects:

   Coding and Maintenance Information:

   History:

   ***************************************************************************** */
#if 1// The code is only for HSIO support(under Linux only)

#include "BaseSharedObject.hxx"
#include "symtab.hxx"
#include "array_typedefs.hxx"
#include "Chrptr1dArray.hxx"
#include "SiteSegmentMap.hxx"
#include "set"
#include "iosfwd"
#include "PinType.hxx"
#include "TestProg.hxx"//include EV_CURTP header
#include "rtts_stubs.h" //for tr_read_int, tr_write_int
#include "utility_macros.h"//for TR_SECURITY_CODE
#include "evIterator.hxx"

//>>Utility function includes
#include "HWT_Primitives.hxx"   //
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
#include "PinBasedReport.hxx"
#include <HSIO_Sequence.hxx>

#include <unordered_map>

/*
//>>only for debugging
const char* emptySrting = "";
const char* getRegName( int regValue )
{
    const char* pName = emptySrting;
    unsigned int arrSize = sizeof( reg_limits ) / sizeof( reg_limits[ 0 ] );
    unsigned int i = 0;
    
    for( ; i < arrSize; ++i )
    {
        if( regValue == (int)reg_limits[ i ].reg_names )
        {
            pName = reg_limits[ i ].name;
            break;
        }
    }
    
    return pName;
}
//<<
bool getLogParams( 
    const char* pPinStr
    , const char* pStartPosStr
    , const char* pCoutStr
    , EV_Pgid& pinGroup //out
    , unsigned int& startPos //out
    , unsigned int& count //out
)
{
    int numPins; //not used
    int* pPinList = 0; //not used
    
    evH_GetPinGroup( const_cast<char*>( pPinStr ), pinGroup, numPins, &pPinList );
    
    Expr startPosExpr( pStartPosStr );
    Expr countExpr( pCoutStr );
    int signedStartPos = startPosExpr.GetIntValue();
    int signedCount = countExpr.GetIntValue();
    
    if( signedStartPos < 0 || signedCount < 0 )
    {    
        std::cerr << " ASSERT: getLogParams() negative start(" << signedStartPos << ") or count(" << count << ") params for log display." << std::endl;                       
        return false;
    }

    startPos = signedStartPos;
    count = signedCount;
    return true;
}
*/
//>>Utility classes and functions
//the getDecSymbolCount is not used
unsigned int getDecSymbolCount( unsigned int value )
{  
    unsigned int symbolCount = 0;
    
    while( 0 != value )
    {
        ++symbolCount;
        value /= 10; //shift left by one dec-symbol
    }

    return symbolCount;
}


//>>RamRegisters class definition
RamRegisters::RamRegisters()
: m_pConverter( 0 )
{
}

RamRegisters::RamRegisters( const RamRegisters& obj )
    : m_indexRegs( obj.m_indexRegs.begin(), obj.m_indexRegs.end() )
    , m_dataRegs( obj.m_dataRegs.begin(), obj.m_dataRegs.end() )
    , m_linkedRegs( obj.m_linkedRegs.begin(), obj.m_linkedRegs.end() )
    , m_orderedMap( obj.m_orderedMap.begin(), obj.m_orderedMap.end() ) 
    , m_linkedRamRegs( obj.m_linkedRamRegs.begin(), obj.m_linkedRamRegs.end() )
    , m_pConverter( obj.m_pConverter )
{
}
  
RamRegisters::~RamRegisters()
{
}
  
void RamRegisters::addIndexReg( int reg )
{
    if( m_indexRegs.end() == find( 
                                    m_indexRegs.begin()
                                    , m_indexRegs.end()
                                    , reg 
                                ) 
    )
    {
        m_indexRegs.push_back( reg );
    }
}

void RamRegisters::addDataReg( int reg )
{
    if( m_dataRegs.end() == find( 
                                    m_dataRegs.begin()
                                    , m_dataRegs.end()
                                    , reg 
                                ) 
    )
    {
        m_dataRegs.push_back( reg );
    }
}    

void RamRegisters::addDataReg( int reg, std::vector< RamRegisters >& ramRegs )
{
    m_linkedRegs.push_back( reg );
    m_orderedMap[ reg ] = m_linkedRamRegs.size();
    m_linkedRamRegs.push_back( ramRegs );
    //TODO: generate an assert if any of the sub-RamRegs has not conversion object pointer
}
void RamRegisters::addLinkedIndexConverter( LinkedIndexConverter* pLinkedIndexConverter )
{
    m_pConverter = pLinkedIndexConverter;
}

void RamRegisters::read( 
    const int tch
    , const unsigned int indexValue
    , std::vector< unsigned int >& outBuffer 
)const
{
    //>>set all index registers with the input value
    std::vector< int >::const_iterator iterIndexRegs;
    for(    iterIndexRegs = m_indexRegs.begin();
            iterIndexRegs != m_indexRegs.end();
            ++iterIndexRegs
    )
    {
/*       
//>>for debugging   
        std::cerr << std::endl << "w index-reg=" << std::dec <<  (*iterIndexRegs) << " tch=" << tch << " value=" << std::hex << indexValue << std::endl;  
//<<for debugging    
*/    
        //write index value into HW`
        tr_write_int(
                *iterIndexRegs
                , tch
                , indexValue
                , TR_SECURITY_CODE  //to be sure that the value will be written
            );
        //<<        
    }
    //<<
    
    int tchNegOffset = PinBasedReport::getNegativeEncoded( tch );
    //>>for each data register, read its value and, if needed, call its linked RamRegister's processing
    std::vector< int >::const_iterator iterDataRegs;  
    for(    iterDataRegs = m_dataRegs.begin();
            iterDataRegs != m_dataRegs.end();
            ++iterDataRegs
    )
    {
        //read value into a temp word
        unsigned int tempData = tr_read_int(
                                        TPA_0   //not used
                                        , *iterDataRegs
                                        , tch
                                        , 0
                                    );    
/*                                          
//>>for debugging   
        std::cerr << "r data-reg=" << std::dec <<  (*iterDataRegs) << " neg-tch=" << tchNegOffset << " value=" << std::hex << tempData << std::endl;  
//<<for debugging     
*/        
        //put data into buffer
        outBuffer.push_back( tempData );                                             
        //<<
        
        //>>if current data-register has one or more linked RamRegister obect, read data of them
        std::vector< int >::const_iterator iterLinkedRegs;
        iterLinkedRegs = find(  m_linkedRegs.begin()
                                , m_linkedRegs.end()
                                , *iterDataRegs 
                            );                    
        
        //if any linked register found for the data, continue processing
        if( m_linkedRegs.end() != iterLinkedRegs ) 
        {
            //there are linked RamRegisters to the current data-registers; 
            //get new index value and read data from linked RamRegisters object: 
            //this may lead to finite recursion
            unsigned int order = m_orderedMap.find( *iterLinkedRegs )->second;
            const std::vector< RamRegisters >& ramRegisters = m_linkedRamRegs[ order ];
            std::vector< RamRegisters >::const_iterator iterRamRegisters;
            
            for(    iterRamRegisters = ramRegisters.begin();
                    iterRamRegisters != ramRegisters.end();
                    iterRamRegisters++ 
            )
            {
                unsigned int linkedIndexValue = iterRamRegisters->getLinkedIndex( tempData );
/*
//>>for debugging   
                std::cerr << "convert value=" << std::hex << tempData <<" to index=" << linkedIndexValue << std::endl;
//<<for debugging                                 
*/
                //this read operation may lead to recursive iteration over all sub-linked RamRegisters
                iterRamRegisters->read( tch, linkedIndexValue, outBuffer );                
            }            
        }//<<else
        //<<if current data-register has one or more linked RamRegister obect, read data of them
    }    
    //<<for each data register, read its value
}


//private method
void RamRegisters::getIndexRegs( std::vector< int >& outVector )const
{
    copy( 
            m_indexRegs.begin()
            , m_indexRegs.end()
            , back_inserter( outVector ) 
        ); 

    //the order to get index registers does not matter: we just want to get all index registers in any order
    //that is why iterating from beginning of std::map is valid
    //std::map< int, std::vector< RamRegisters > >::const_iterator iterMapRamRegs;                    
    std::vector< std::vector< RamRegisters > >::const_iterator iterVectorRamRegs;
    for(    iterVectorRamRegs = m_linkedRamRegs.begin();
            iterVectorRamRegs != m_linkedRamRegs.end();
            ++iterVectorRamRegs
    )
    {
        std::vector< RamRegisters >::const_iterator iterRamRegs;
        
         for(   iterRamRegs = iterVectorRamRegs->begin();
                iterRamRegs !=iterVectorRamRegs->end();
                ++iterRamRegs
        )
        {
            //recursive call of getIndexRegs for sub-RamRegisters object
            iterRamRegs->getIndexRegs( outVector );
        }
    }
}

//public method
void RamRegisters::getAllIndexRegs( std::vector< int >& outVector )const
{
    outVector.clear();
    getIndexRegs( outVector );
}

unsigned int RamRegisters::getLinkedIndex( unsigned int data )const
{
    if( 0 == m_pConverter )
    {
        std::cerr << "RamRegisters::getLinkedIndex() Desidn issue." << std::endl;
        throw (-1);
    }

    return m_pConverter->getIndex( data );
}
//<<RamRegisters class declarations

std::string intToString( const int i )
{
    char indexData[1024];
    sprintf( indexData, "%d", i );
    return std::string( indexData );
}

const char* AddressConverter::formatString = "%u(%x)";
unsigned int AddressConverter::calcDataLength( unsigned int indexValue )
{
    char indexData[1024];
    return sprintf( indexData, formatString, indexValue, indexValue );
}

std::string AddressConverter::getFormatedData( unsigned int value )
{   
    char indexData[1024];
    sprintf( indexData, formatString, value, value );
    
    return std::string( indexData );    
}

std::string IndexConverter::convert( void* pData, unsigned int ) const
{
    unsigned int index = *(reinterpret_cast< unsigned int* >( pData )) ;
    
    std::ostringstream oss;
    oss << std::setw( DataConverter::getDataLength() ) <<  std::left << getFormatedData( index );
    return std::string ( oss.str() );
}
//<<Utility classes and functions

/***************************************************/
//>>Base PinBasedReport class implementation
PinBasedReport::PinBasedReport( 
    FILE* pFile
    , ev_RTLS_pin_direction pinDirection
    , const char* pPinGroupStr
    , const char* pStartPosStr
    , const char* pPosCountStr
    , MAX_INDEX_VALUE maxVecIndex
    , const ColumnCaption& indexColumn
    , const ColumnCaption& piColumnTemplate    
    , unsigned int indexIterCount
)
    : m_outStream( fileno( pFile ) )
    , m_pTableHeader( 0 )
    , m_pDataRowPrinter( 0 )
    , m_startPos( -1 )
    , m_maxPos( -1 )
    , m_activeSite( EV_CURTP->GetDisplayableSite() )
    , m_pinDirection( pinDirection )
    , m_idxColumn( indexColumn )
    , m_pinColumnTemplate( piColumnTemplate )
    , m_indexIterCount( indexIterCount )
{    
    m_buffer.reserve( 10 );       
    m_backupIndexValues.reserve( MAX_PIN_COUNT );       
    
    //>>get original-raw pin group
    int numPins; //not used
    int* pPinList = 0; //not used
    
    evH_GetPinGroup( const_cast<char*>( pPinGroupStr ), m_rawPinGroup, numPins, &pPinList );
    //<<get original-raw pin group
    
    //>>set vector positions
    Expr startPosExpr( pStartPosStr );
    Expr countExpr( pPosCountStr );
    int startPos = startPosExpr.GetIntValue();
    int count = countExpr.GetIntValue();
    
    if( startPos >= 0 && startPos < maxVecIndex )
    {
        m_startPos = startPos;
    }
    
    if( count >= 0 )
    {
        m_maxPos = std::min( (int)maxVecIndex, m_startPos + count );
    } 
    //<<set vector positions
    
    m_pTableHeader = new TableHeader( m_outStream );
    
    //if m_maxPos is used instead of maxVecIndex in index-column calculation, 
    //the the lencght will be dynamically fit the maximal value(longest data) during this display session
    unsigned int idxColumnDataLength = IndexConverter::calcDataLength( maxVecIndex );
    m_idxColumn.setDataLength( idxColumnDataLength );  
    m_indexConverter.setDataLength( idxColumnDataLength );  
    
    m_pinDirs.reserve( MUX_SUB_COUMN_COUNT ); 
//>>DEBUG    
    if( 0 == m_indexIterCount )
    {
        std::cerr << "ASSERT: Design issue. Index iterator is 0." << std:: endl;
    }
//<<DEBUG      
    //<<  
}   

PinBasedReport::~PinBasedReport()
{
    if( 0 != m_pTableHeader )
    {
        delete m_pTableHeader;
    }
    
    if( 0 != m_pDataRowPrinter )
    {
        delete m_pDataRowPrinter;
    }
}

bool PinBasedReport::DisplayData()
{
    if( -1 == m_startPos ||
        -1 == m_maxPos 
    )
    {
        return false;
    }
        
    if( false == setPins() )
    {
        return false;
    }
    
    //>>call pure-virtual setRegs method implemented in derived classes
    setRegs();  
    //<< 
    
    displayTable();
    return true;
}

bool PinBasedReport::setPins()
{       
    unsigned int pinFormat = getPinFomrat();
    //<<
    
    //>>clear old test-channels
    m_tchOffsetList.clear();
    //<<
    std::unordered_map< int, std::string > formatToPinNamesMap;
    std::unordered_map< int, std::string >::iterator iterFormatToPinNamesMap;
    std::unordered_map< int, ev_RTLS_pin_direction > tchToDirMap;
    evPinIterator evPinIter( m_rawPinGroup );
    evPinIter.Start();//put back to the beginning
    for(    EV_Pgid currPin = evPinIter.Next(); 
            false == evPinIter.Done(); 
            currPin = evPinIter.Next() 
    )    
    {
        if( SERDES_PIN != currPin.GetPinType() )
        {
            //skipp all non-serdes pins            
            continue;
        }
        
        //>>get current pin direction
        ev_RTLS_pin_direction currPinDir = currPin.GetEVO_PinType()->GetDirection();
        //<<
        
        //>>For non-SDRAM case, save only pins with valid directions, others are stripped 
        if( BIDIRECT_PIN != m_pinDirection  )
        {                   
            if( m_pinDirection != currPinDir )
            {
                continue;
            }
        }  
        //<<For non-SDRAM case
        
        
        //>>get channel number in positive encoding
        unsigned int tchOffset = getTchOffset( currPin, m_activeSite );
        unsigned int firstFmtChOffest = tchOffset - ( tchOffset % pinFormat );        
        //<<
                                
        unsigned int formatOffset = firstFmtChOffest / pinFormat;
        iterFormatToPinNamesMap = formatToPinNamesMap.find( formatOffset );
        if( formatToPinNamesMap.end() == iterFormatToPinNamesMap )
        {
            //the pin's format group is new
            //>>the formatOffset is not found, add the pin-name with formatOffset key
            formatToPinNamesMap[ formatOffset ] = currPin.GetName();
            //<<
            
            //>>convert test-channel's offset to negative encoding and save
            int negTchOffset = getNegativeEncoded( firstFmtChOffest );
            m_tchOffsetList.push_back( negTchOffset );
            //<<
            
            //>>save the pin's direction: this is used only for SDRAM memory dump
            tchToDirMap[ negTchOffset ] = currPinDir;
            //<<save the pin's direction
        }
        else
        {
            //the pin's format group is not new
            //concatinate the current pin-name with old pin(s)
/*            
//>>DEBUG
            std::cerr<< "Old pin-name: " <<  iterFormatToPinNamesMap->second << std::endl;    
//<<DEBUG
*/            
            std::string pairName;
            char mergeSymb = '/';
            
            if( 2 == pinFormat 
                || ( 4 == pinFormat && BIDIRECT_PIN != m_pinDirection ) )
            {
                //for pinFormat == 2 put Positive pin-name prior to Negative pin-name
                //if current channel is equal to firstFmtChOffest(which is P-channel), then the old was N-channel
                if( tchOffset == firstFmtChOffest )
                {
                    //add current P before old - N
                    pairName = currPin.GetName();
                    pairName.append( 1, mergeSymb );
                    pairName.append( iterFormatToPinNamesMap->second ); 
                }
                else
                {
                    //add current is N after old - P
                    pairName = iterFormatToPinNamesMap->second;
                    pairName.append( 1, mergeSymb );
                    pairName.append( currPin.GetName() );                 
                }                 
            }
            else
            {
                //>>add the currnet pin-name to the end
                pairName = iterFormatToPinNamesMap->second;
                pairName.append( 1, mergeSymb );
                pairName.append( currPin.GetName() );
                //<<
            }

            //>>save the new name
            iterFormatToPinNamesMap->second = pairName;
            //<<
/*
//>>DEBUG
            std::cerr<< "New pin-name: " <<  iterFormatToPinNamesMap->second << std::endl;    
//<<DEBUG 
*/                       
        }    
    }//for each pin
   
    //>>if no serdes test-channel is found return false
    if( 0 == m_tchOffsetList.size() )
    {
        return false;
    }  
    //<<
     
    std::vector< const char* > pinNames;    
    std::vector<int>::iterator iterTchs;
    
    pinNames.reserve( MUX_SUB_COUMN_COUNT );
    m_pinDirs.clear();
    for(    iterTchs = m_tchOffsetList.begin();
            iterTchs != m_tchOffsetList.end();
            ++iterTchs
    )
    {     
        unsigned int firstFmtChOffest = getPositiveEncoded( *iterTchs );  
        unsigned int formatOffset = firstFmtChOffest / pinFormat;        
        pinNames.push_back( formatToPinNamesMap[ formatOffset ].c_str() );
        m_pinDirs.push_back( tchToDirMap[ firstFmtChOffest ] );        
/*    
//>>DEBUG
        //For SDRAM case only, save pin directions
        //if( BIDIRECT_PIN == m_pinDirection  )
        {
            std::cerr<< pinNames.back() <<  " offset=" << formatOffset << " neg-tch= " << *iterTchs << " pos-tch=" << getPositiveEncoded( *iterTchs ) << " dir=" << ( pinDirs.back() == INPUT_PIN ? "INPUT_PIN" : "OUTPUT_PIN" ) << std::endl;   
        }        
//<<DEBUG
*/
    }
     
    //>>call implementation of setTableConfig for derived class
    setTableConfig( pinNames );
     //<<
                
    return true;
}

void PinBasedReport::addConverter( const DataConverter& converter )
{                                            
    m_pDataRowPrinter->addDataColumnPrinter( converter );
}

void PinBasedReport::setTableConfig( 
    const std::vector< const char* >& pinNames
)
{    
    //>>setup table header
    //add index column   
    m_pTableHeader->addCaption( getIndexColumn() );
     
    //for_each pin get its name and create a corresponding column with it    
    std::vector< const char* >::const_iterator iterPinName;
        
    for(    iterPinName = pinNames.begin();
            iterPinName != pinNames.end();
            ++iterPinName
    )
    {           
        m_pTableHeader->addCaption( buildPinColumn( *iterPinName ) );
    }
    
    
    //>>setup row-printer
    m_pDataRowPrinter = new DataRowPrinter( 
                                    m_outStream
                                    , m_pTableHeader->getOrderedColumns()
                                    , 1
                                    , ( false == m_pinColumnTemplate.hasSubColumns() )//if the template has several subcolumns, the converter to pin-column relation is not one-to-one
                                );    
     
    //>>Add Index-converter
    addConverter( getIndexConverter() );
    //<<
    
    //>>call derived class implemented virtual method
    setConverters();
    //<<
     
    //>>throw exception if table is invalid
    m_pDataRowPrinter->finalize();
    //<<
}

void PinBasedReport::addIndexReg( int reg )
{
    m_ramRegisters.addIndexReg( reg );
}

void PinBasedReport::addDataReg( int reg )
{
    m_ramRegisters.addDataReg( reg );
}

unsigned int PinBasedReport::getPinCount() const
{
    return m_tchOffsetList.size();
}

const std::vector< ev_RTLS_pin_direction >& PinBasedReport::getPinDirections() const
{
    return m_pinDirs;
}

void PinBasedReport::displayTable() 
{    
    //>>display header
    m_pTableHeader->display();
    //<<
    
    //>>save HW state
    backupHWState();
    //<<
    
    std::vector< int >::iterator iterTch;
    
    //for_each vector position
    unsigned int entryCount = m_maxPos - m_startPos;
    unsigned int currIndex;
    unsigned int i;
    for(    i = 0, currIndex = m_startPos;
            i < entryCount;
            ++currIndex
    )
    {   
        for(    unsigned int currIndexIter = 0;
                ( currIndexIter < m_indexIterCount && i < entryCount );//controlls row display by symbol count for BRAM/SDRAM  reports                 
                ++currIndexIter, ++i
        )
        {                      
            //>>display vector index
            m_pDataRowPrinter->display( &currIndex, currIndexIter );//currIndexIter is not used
            //<<
            
            //>>for_each data register, read data from HW into m_buffer         
            for(    iterTch = m_tchOffsetList.begin();
                    iterTch != m_tchOffsetList.end();
                    ++iterTch
            )        
            {
                //>>read pin-data from HW into buffer
                readPinDataFromHW( *iterTch, currIndex );
                //<<       
                
                //calls displayBuffer of dervied class
                displayBuffer( currIndexIter );
            }
            //<<for_each data register, read data from HW into m_buffer
        }
    }
    
    //>>restore HW state
    restoreHWState();
    //<<
}

void PinBasedReport::backupHWState()
{
    m_ramRegisters.getAllIndexRegs( m_backupIndexRegs );
    
    //>>clean old values
    m_backupIndexValues.clear();
    //<<
    
    //>>for_each test-channel, read index-register's current value and store for later restore
    std::vector< int >::const_iterator iterNegTch;     
    for(    iterNegTch = m_tchOffsetList.begin();
            iterNegTch != m_tchOffsetList.end();
            ++iterNegTch
    )    
    {   
        //>>read index register value and store it        
        std::vector<int>::const_iterator iterIndexReg;
        
        for(    iterIndexReg = m_backupIndexRegs.begin();
                iterIndexReg != m_backupIndexRegs.end(); 
                ++iterIndexReg
        )
        {
            m_backupIndexValues.push_back( 
                tr_read_int(
                    TPA_0   //not used
                    , *iterIndexReg
                    , *iterNegTch
                    , 0
                )          
            );
        }
        //<<read index register value and store it 
    }
    //<<    
}

void PinBasedReport::restoreHWState()const
{
    //>>for_each test-channel, write index-register's backup value
    int i;
    std::vector< int >::const_iterator iterNegTch;
     
    for(    iterNegTch = m_tchOffsetList.begin(), i = 0;
            iterNegTch != m_tchOffsetList.end();
            ++iterNegTch, ++i
    )    
    {
        //>>write index register value      
        std::vector<int>::const_iterator iterIndexReg;        
        for(    iterIndexReg = m_backupIndexRegs.begin();
                iterIndexReg != m_backupIndexRegs.end(); 
                ++iterIndexReg
        )
        {
            tr_write_int(
                *iterIndexReg
                , *iterNegTch
                , m_backupIndexValues[ i ]
                , TR_SECURITY_CODE  //to be sure that the value will be written
            );
        }
        //<<write index register value 
    }
    //<<      
}

void PinBasedReport::readPinDataFromHW( 
    int tch
    , unsigned int index 
)
{ 
    //>>clear old data from buffer
    m_buffer.clear();
    //<< 
      
    m_ramRegisters.read( tch, index, m_buffer )  ; 
}

void PinBasedReport::displayBuffer( 
    unsigned int currIndexIterNumber 
) const
{    
/*
//>>debug
    std::cerr << std::endl << "current buffer[" << m_buffer.size() << "]: " << std::hex;
    copy( m_buffer.begin(), m_buffer.end(), ostream_iterator< unsigned int >(std::cerr, ", ") );
    std::cerr << std::endl;
//<<debug
*/
    
    //call display method while it retunrs TRUE. 
    void* pData = const_cast< void* > ( reinterpret_cast< const void* > ( &m_buffer ) );        
        
    //>>call display() virtual method while the iterated column is not displayed completely
    while( false == m_pDataRowPrinter->display( const_cast<void*> ( pData ), currIndexIterNumber ) );
    //<<   
}

const ColumnCaption& PinBasedReport::getIndexColumn() const
{
    return m_idxColumn;
}

const ColumnCaption PinBasedReport::buildPinColumn( const char* pinName ) const
{
    //use return valueoptimisation
    return ( ColumnCaption( m_pinColumnTemplate, pinName ) );
}

const IndexConverter& PinBasedReport::getIndexConverter() const
{
    return m_indexConverter;
}

unsigned int PinBasedReport::getPositiveEncoded( int pin )  
{      
    unsigned int posPin = pin;
      
    if( pin < 0 )
    {
        posPin = (-1) * pin - 1;
    } 
    
    return posPin;
}

int PinBasedReport::getNegativeEncoded( unsigned int pin )  
{      
    int negPin = (int)pin;
        
    if( negPin >= 0 )
    {
        negPin = ( ( -1 )*( negPin + 1 ) );
    } 
    
    return negPin;
}

unsigned int PinBasedReport::getTchOffset( const EV_Pgid& pin, ev_SiteNumber site ) const
{
    int tch = pin.GetTCNum( site ); 
    if( tch >= getFirstTch() )
    {
        tch -= getFirstTch();
    }    
           
    return getPositiveEncoded( tch );
}

unsigned int PinBasedReport::getFirstTch()const
{
    //the first test-channel for all currently supported reports is HSIOTX1P
    extern int UTL_GetFirstHsioResource ();
    return UTL_GetFirstHsioResource ();    // HSIOTX1P;
}

unsigned int PinBasedReport::getPinFomrat() const
{
    //the needed format is FM002 for all currently supported reports
    return 2;
}
//<<Base PinBasedReport class implementation

/////////////////////////////////////////////////
const char* PinSequencesUtil::reportDescription = "\nNote: Displays sequences of given pin(s)\n    SEQUENCE - Sequence name             ADDRESS - Sequence address in memory\n    TYPE     - Sequence type (TX, RX)    LENGTH  - Sequence length";  

const char* PinSequencesUtil::seqTypeTxName = "TX";
const char* PinSequencesUtil::seqTypeRxName = "RX";
const char* PinSequencesUtil::seqLabelColumnName = "SEQUENCE";
const char* PinSequencesUtil::seqTypeColumnName = "TYPE";
const char* PinSequencesUtil::seqAddrColumnName = "ADDRESS";
const char* PinSequencesUtil::seqLengthColumnName = "LENGTH"
;
const unsigned int PinSequencesUtil::SEQ_LABEL_MAX_LENGTH = 32; 
const unsigned int PinSequencesUtil::seqLabelColumnMaxLength = std::max( (unsigned int)strlen(PinSequencesUtil::seqLabelColumnName), PinSequencesUtil::SEQ_LABEL_MAX_LENGTH );//32_to_64_porting
const unsigned int PinSequencesUtil::seqPinTypeColumnMaxLength = std::max( strlen(PinSequencesUtil::seqTypeColumnName), strlen(PinSequencesUtil::seqTypeTxName) );
const unsigned int PinSequencesUtil::seqAddressColumnMaxLength = std::max( (unsigned int)strlen( PinSequencesUtil::seqAddrColumnName ), AddressConverter::calcDataLength( SDRAM_INDEX ) );//32_to_64_porting
const unsigned int PinSequencesUtil::seqLenColumnMaxLength = std::max( (unsigned int)strlen(PinSequencesUtil::seqLengthColumnName), getDecSymbolCount( 0xFFFFFFFF ) );//32_to_64_porting
    
const ColumnCaption PinSequencesUtil::seqLabelColumn( PinSequencesUtil::seqLabelColumnName, PinSequencesUtil::seqLabelColumnMaxLength );
const ColumnCaption PinSequencesUtil::seqPinTypeColumn( PinSequencesUtil::seqTypeColumnName, PinSequencesUtil::seqPinTypeColumnMaxLength );
const ColumnCaption PinSequencesUtil::seqAddressAddrColumn( PinSequencesUtil::seqAddrColumnName, PinSequencesUtil::seqAddressColumnMaxLength );
const ColumnCaption PinSequencesUtil::seqLenColumn( PinSequencesUtil::seqLengthColumnName, PinSequencesUtil::seqLenColumnMaxLength );

PinTablePrinter::PinTablePrinter( 
    fdostream& fout
    , const TableHeader& header
)
    : m_fout( fout )
    , m_tableHeader( header )
{
}

void 
PinTablePrinter::operator() ( std::map< int , SequenceEntry >::const_reference sequenceMapEntryRef )
{
    const SequenceEntry& sequenceEntry = sequenceMapEntryRef.second;

    std::vector< unsigned int > columnLengths = m_tableHeader.getTopColumnLengths();
    
//>>DEBUG    
    if( sequenceEntry.size() != columnLengths.size() )
    {
        m_fout << "Design issue: number of sequences is not match to table header size!" << std::endl;
        throw 0;
    }
//<<DEBUG
    
    unsigned int entryCount = sequenceEntry.size();
    for(    unsigned int i = 0;
            i < entryCount;
            ++i 
    )
    {
        unsigned int actualDataLength = columnLengths[ i ] - 1;
        
        std::ostringstream oss;            
        oss << std::setw( actualDataLength ) <<  std::left;
        if( 2 == i ) //very bad solution: it is assumed that the ADDRESS column is always 3rd in this report
        {
            oss << AddressConverter::getFormatedData ( atoi( sequenceEntry[ i ].c_str() ) );
        }
        else
        {
            oss << sequenceEntry[ i ];
        }
        
        std::string data( oss.str() );        
                
        //copy data into the stream
        unsigned int j;
        
        for(    j = 0; 
                j < actualDataLength;
                ++j
        )
        {
            m_fout << data[ j ];
        }
    
        m_fout << ' ';        
        //<<get cel data and display it
    }
    
    m_fout << std::endl;
}
//<<For each PinEntryPrinter and PinTablePrinter implementation


//>>PinBasedSequencesReport class implementation
PinBasedSequencesReport::PinBasedSequencesReport(
    FILE* pFile
    , const char* pPinGroupStr
    //, const ColumnCaption& piColumnTemplate
)
    : m_outStream( fileno( pFile ) )
    , m_tableHeader( m_outStream )
{
    //>>get original-raw pin group
    int numPins; //not used
    int* pPinList = 0; //not used
    
    evH_GetPinGroup( const_cast< char* >( pPinGroupStr ), m_rawPinGroup, numPins, &pPinList );
    //<<get original-raw pin group
    
    m_tableHeader.addCaption( PinSequencesUtil::seqLabelColumn );
    m_tableHeader.addCaption( PinSequencesUtil::seqPinTypeColumn );
    m_tableHeader.addCaption( PinSequencesUtil::seqAddressAddrColumn );
    m_tableHeader.addCaption( PinSequencesUtil::seqLenColumn );
}        

PinBasedSequencesReport::~PinBasedSequencesReport()
{
}

//>>the interface to display sequence data 
bool PinBasedSequencesReport::DisplayData()
{
    HSIO_SequenceMgr* pSeqMgr = HSIO_SequenceMgr::getInstance ();
    if ( NULL == pSeqMgr  ) 
    {
        return false;
    }
    
    int numSequences = pSeqMgr->getNumSequences();
    const HSIO_Sequence* pSeq = 0;
    AddrToEntryMap* pEntries = 0;
    
    evPinIterator evPinIter( m_rawPinGroup );
    //>>fill m_txAddrEntryMap and m_rxAddrEntryMap
    bool isEmpty = true;
    for(    int i = 0;
            i < numSequences;
            ++i
    )
    {
        pSeq = pSeqMgr->getSequence( i );
        if( 0 == pSeq )
        {
            continue;//is this possible to happen?
        }
        
        //get sequence pins
        const EV_Pgid& seqPinGroup = pSeq->getPins(); 

        //put back to the beginning
        evPinIter.Start();
        
        bool isCurrSequneceIntersectWithPinGruop = false;
        //>>iterate on all HWT pins
        for(    EV_Pgid currPin = evPinIter.Next(); 
                false == evPinIter.Done(); 
                currPin = evPinIter.Next() 
        ) 
        {
            if( SERDES_PIN != currPin.GetPinType() )
            {
                //skipp all non-serdes pins            
                continue;
            }                       
                    
            if ( false == seqPinGroup.HasIntersection( currPin ) )
            {
                //if the current HWT pin  does not intersect with current sequence's seqPinGroup, process next sequence
                continue;            
            }     

            isCurrSequneceIntersectWithPinGruop = true;
            break;                                     
        }
   
        if( false == isCurrSequneceIntersectWithPinGruop )
        {
            continue;
        }
                   
        //>>create PerPinEntries object and initialize it                        
        const std::string& seqName = pSeq->getName();
        const HSIO_Sequence::HSIO_SequenceType seqType = pSeq->getSequenceType();            
        const int seqAddr = ( const_cast< HSIO_Sequence* >( pSeq ) )->getSeqMemAddr();
        const int seqLen = pSeq->getSeqMemSize();
        
        //>>create SequenceEntry  object and initialize it
        SequenceEntry seqEntry;
        seqEntry.push_back( seqName );
        seqEntry.push_back( HSIO_Sequence::HSIO_SendSequence == seqType ? PinSequencesUtil::seqTypeTxName : PinSequencesUtil::seqTypeRxName );
        seqEntry.push_back( intToString( seqAddr ) );
        seqEntry.push_back( intToString( seqLen ) );
        //<<create SequenceEntry  object and initialize it
                         
        //>>Store pinEntries object
        pEntries = ( ( HSIO_Sequence::HSIO_SendSequence == seqType ) ? &m_allTxEntries : &m_allRxEntries ); 
        (*pEntries)[ ( ( int )seqAddr ) ] = seqEntry;
        //<<Store pinEntries object if it contains eny entry 
        //<<create PerPinEntries object and initialize it       
    }
    //<<iterate on all HWT pins
    
    //>>Create printer
    PinTablePrinter pinTablePrinter( m_outStream, m_tableHeader );
    //<<
    
    //display table header
    m_tableHeader.display(); 
    
    //>>display m_allTxEntries
    for_each(   m_allTxEntries.begin()
                , m_allTxEntries.end()
                , pinTablePrinter 
        );
    //<<display m_allTxEntries
    
    //>>display m_allRxEntries
    for_each(   m_allRxEntries.begin()
                , m_allRxEntries.end()
                , pinTablePrinter 
        );
    //<<display m_allRxEntries    
    
    return true;
}  
//<<PinBasedSequencesReport class implementation
#endif//#if !defined ( sun4 )// The code is only for HSIO support(under Linux only)

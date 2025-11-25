/* ****************************************************************************
   Copyright (C) LTX 1989.  All rights reserved.      

   File: TableDataPrinter.cxx

   Created:  Hayk Hovsepyan

   Purpose: Display data in table-look format

   Example:

   Performance:

   Bugs:

   Limitations and Side Effects:

   Coding and Maintenance Information:

   History:

   ***************************************************************************** */
#if 1// The code is only for HSIO support(unde Linux)

//>>TableDataPrinter.hxx includes
#include <stdio.h>
#include <iostream>
#include <vector>
#include <deque>
#include <algorithm>
#include <functional>
#include <iterator>
#include <sstream>
#include <iomanip>
#include <cstring>
//<<

//include TableDataPrinter.hxx after its includes
#include "TableDataPrinter.hxx"

ColumnCaption::~ColumnCaption()
{
    //std::cerr << "Column desctroyed. This=" << this << " title=" << this->m_pTitle << std::endl;
}


ColumnCaption::ColumnCaption( const ColumnCaption& caption )
   : m_pTitle( caption.m_pTitle )
   , m_titleLength( caption.m_titleLength )
   , m_hasLeftBorder( caption.m_hasLeftBorder )
   , m_maxLength( caption.m_maxLength )
   , m_nestedLevel( caption.m_nestedLevel )
   , m_depth( caption.m_depth ) 
   , m_isVerticalText( caption.m_isVerticalText )
   , m_subCaptions( caption.m_subCaptions.begin(), caption.m_subCaptions.end() )
{
    //std::cerr << "Column constructed. This=" << this << " title=" << this->m_pTitle << std::endl;    
    m_subCaptions.reserve( MUX_SUB_COUMN_COUNT );    
}
 
ColumnCaption& ColumnCaption::operator=( const ColumnCaption& caption )
{
   m_pTitle = caption.m_pTitle;
   m_titleLength = caption.m_titleLength;
   m_hasLeftBorder = caption.m_hasLeftBorder;
   m_maxLength = caption.m_maxLength;
   m_nestedLevel = caption.m_nestedLevel;
   m_depth = caption.m_depth;
   m_isVerticalText = caption.m_isVerticalText;

   //>>copy sub-columns
   m_subCaptions.erase( m_subCaptions.begin(), m_subCaptions.end() );
   m_subCaptions.insert( m_subCaptions.begin(), caption.m_subCaptions.begin(), caption.m_subCaptions.end() ) ;
   //<<

   return *this;
}   

ColumnCaption::ColumnCaption( 
    const char* pTitle    
    , unsigned int maxDataLength //max data length for column
    , bool hasLeftBorder //display border or not
    , bool isVerticalText
)
   : m_pTitle( pTitle )
   , m_hasLeftBorder( hasLeftBorder )
   , m_maxLength( maxDataLength )
   , m_nestedLevel( 0 )
   , m_depth( 0 )
   , m_isVerticalText( isVerticalText )
{
    //std::cerr << "Column constructed. This=" << this << " title=" << this->m_pTitle << std::endl;
    
    m_subCaptions.reserve( MUX_SUB_COUMN_COUNT );
        
    if( 0 != pTitle )
    {
        m_titleLength = static_cast<unsigned int> ( strlen( pTitle ) );
        
        if( false == m_isVerticalText )
        {
            //to be sure that the title will fit in the column capture
            m_maxLength = std::max<unsigned int>( m_maxLength, m_titleLength );
        }
    }
   
    //>>collumn will have a space after data
    ++m_maxLength;
    //<<
    
    //>>border will add one more charecter
    if( true == hasLeftBorder )
    {
        ++m_maxLength;
    }
    //<<
}

ColumnCaption::ColumnCaption( 
    const ColumnCaption& obj
    , const char* pTitle
)
{
    //>>call ColumnCaption::operator=()
    *this = obj;
    //<<
    
    if( obj.m_pTitle == "" &&  0 != strcmp( "", pTitle ) )
    {
        m_pTitle = pTitle;
        m_titleLength =  static_cast<unsigned int> ( strlen( pTitle ) );
        
        //skip changeing column length if the column title is vertical
        if( true != m_isVerticalText )
        {
            setDataLength( m_titleLength );
        }
    }    
}

void ColumnCaption::addSubCaption( const ColumnCaption& caption )
{
    if( this == &caption )
    {
        return;
    }
    
    if( true == m_isVerticalText )
    {
        std::cerr << "ASSERT: design issue. Adding a subculmn to a column with vertical text is not supported yet." << std::endl;
    }
    
    //>>If the current column going to have sub-columnes, then its length should be sum of its subcolumns, reset its value
    if( 0 == m_subCaptions.size() )
    {
        m_maxLength = 0;
    }
    //<<

    //>>add caption to the current object
    m_subCaptions.push_back( caption );
    //<<
    
    //>>increment depth
    //increment by one after first sub-column addition
    m_depth = std::max< int >( m_depth, caption.m_depth + 1 );
/*
    if( 0 == m_depth )
    {
        //++m_depth;
        m_depth = caption.m_depth + 1;
    }
    else
    {
        m_depth = std::max( m_depth, caption.m_depth + 1 );
    }

    //include sub-columns depths
    //m_depth += caption.m_depth;
    //<<increment depth
*/    
    //>>set all left-most borders of sub-captions
    if( true == m_hasLeftBorder 
        //add border only for left-most(which is the first) sub-column
        && 1 == m_subCaptions.size() 
    )
    {
        std::vector< ColumnCaption >* pSubCaptions = &m_subCaptions;
        
        while( 0 != pSubCaptions->size() )    
        {
            //>>check before incrementing column length: 
            //user may forget and add left border for sub-caption manually
            if( false == pSubCaptions->begin()->m_hasLeftBorder )
            {
                //>>set left border
                pSubCaptions->begin()->m_hasLeftBorder = true;
                //<<
                
                //>>increment column length
                ++pSubCaptions->begin()->m_maxLength;
                //<<
            }
            //<<check before incrementing column length
            
            pSubCaptions = &pSubCaptions->begin()->m_subCaptions;
        }
    }
    //<<set all left-most borders of sub-captions 
    
    //>>Increment nested level values for all sub-cpations
    IncrementNestedLevels incrNestedLevels;
    
    incrNestedLevels( m_subCaptions.back() );
    //<<
    
    //>>include added caption column length into upper column
    m_maxLength += m_subCaptions.back().m_maxLength;
    //<<
}

void ColumnCaption::display ( 
    std::ostream& outStream
    , unsigned int level
)const
{
    if( true == m_isVerticalText )
    {
        std::cerr << "ASSERT: desdign issue. The ColumnCaption::display() does not support vertical title printing yet." << std::endl;
    }
    
    unsigned int length = m_maxLength;
    
    //>>display border
    if( true == m_hasLeftBorder )
    {
        outStream << tableBorder_G;
        if( 1 <= length )
        {
            length -= 1;
        }
    }
    //<<
      
    if( 0 == length )  
    {
        return;
    }
    
    //>>display column title cell    
    if( level == m_nestedLevel )
    {   
        if( m_titleLength < length )     
        {
            //>>display full title
            outStream << m_pTitle;
            length -= m_titleLength;
        }
        else
        {
            //>>decrement by one do declude last space of a column
            --length;
            //<<
            
            const std::string padding = "...";
            //>>display part of title and add "..." padding
            if( length >= 3 )
            {
                length -= 3;
                copy( m_pTitle.begin(), m_pTitle.begin() + length, std::ostream_iterator<char> (outStream) );
            }
            
            outStream << padding;
            //>>set to tidplay a single space column delimiter
            length = 1;
            //<<
        }
    }
    
    //output spases for columns alignments   
    outStream << std::setw( length ) <<  std::setfill( ' ' ) << "";

    //<<display column tytle cell
}

void ColumnCaption::setDataLength(  unsigned int length )
{
    if( 0 != m_subCaptions.size() )
    {
        return;
    }
    
    ++length;
    if( true == m_hasLeftBorder )
    {
        ++length;
    }
    
    m_maxLength = length;
}

unsigned int ColumnCaption::getLength()const
{
    return m_maxLength;
}

bool ColumnCaption::hasLeftBorder() const
{
    return m_hasLeftBorder;
}

bool ColumnCaption::hasSubColumns() const
{
    return ( 0 != m_subCaptions.size() );
}

ColumnCaption defaultIndexColumn_G = ColumnCaption( "IDX" );
//<<ColumnCaption class implementation


//>>TableHeader class implementation
TableHeader::TableHeader( std::ostream& outStream )
    : m_outStream( outStream )
{
    //std::cerr << "TableHeader constructed. This=" << this << std::endl;
    m_topCaptions.reserve( MUX_SUB_COUMN_COUNT );
}

TableHeader::~TableHeader()
{
    //std::cerr << "TableHeader desctroyed. This=" << this << " column-size=" << this->m_topCaptions.size() << std::endl;
}

void TableHeader::addCaption( const ColumnCaption& caption )
{
    m_topCaptions.push_back( caption );
}

int TableHeader::getRowCount()  const
{
    int maxRowCount = 0;

    std::vector< ColumnCaption >::const_iterator iter;

    for(   iter = m_topCaptions.begin();
            iter != m_topCaptions.end();
            ++iter
     )
    {
        if( false == iter->m_isVerticalText )
        {
            maxRowCount = std::max<int>( maxRowCount, iter->m_depth );
        }
        else
        {
            maxRowCount = std::max<int>( maxRowCount, iter->m_titleLength );
        }
    }

    return maxRowCount;
}

void  TableHeader::display()const
{
    int rowCount = getRowCount();//0 means, we have 1 row   
    unsigned int headerLength;
    
    //check whether test direction is vertical for 2nd column(pin-columns start from 2)
    if( true != m_topCaptions[0].m_isVerticalText )
    {     
        std::deque< ColumnCaption > nodes;
    
        copy( 
            m_topCaptions.begin()
            , m_topCaptions.end()
            , back_inserter( nodes ) 
        );    
        
        for( int level = 0; level <= rowCount; ++level )
        {
            PrintHeaderCell cellPrinter( m_outStream, level, ( 0 == level ) );
            PrintHeaderCell retValue_for_each;
    
            //>>print current nodes
            retValue_for_each = for_each(
                nodes.begin()
                , nodes.end()
                , cellPrinter
            );
            //<<
    
            if( 0 == level )
            {
                headerLength = retValue_for_each.getHeaderLength();
            }
    
            //>>add end-line
            m_outStream << std::endl;
            //<<
    
            //>>create new node list and replace 
            unsigned int size = static_cast<unsigned int>( nodes.size() );
            for( unsigned int i = 0; i < size; ++i )
            {
                //>>get front element
                ColumnCaption& node = nodes.front();                        
                
                //>>If curretn node has not any sub-column, move itself to the end of list 
                //to have the same column order
                if( 0 == node.m_subCaptions.size() )
                {
                    //add element to the end of list
                    nodes.push_back( node );
                    
                    //remove itself from begining
                    nodes.pop_front();                
                }
                else
                {
                    //add sub-columns to the end of list
                    copy(
                    node.m_subCaptions.begin()
                    , node.m_subCaptions.end()
                    , back_inserter( nodes )                    
                    );
                    
                    //remove parent from begining
                    nodes.pop_front();  
                }
                //<<
            }       
            //<<              
        }       
    }
    else
    {
        //the header text should be printed vertically
        headerLength = 0;
        unsigned int columnLength;         
        std::vector< ColumnCaption >::const_iterator iterNodes;
        
        for( int level = 0; level < rowCount; ++level )
        {
            for(    iterNodes = m_topCaptions.begin(); 
                    iterNodes != m_topCaptions.end(); 
                    ++iterNodes
            )
            {                
                if( true == iterNodes->m_hasLeftBorder )
                {
                    m_outStream << tableBorder_G;                    
                }
                
                if( 0 == level )
                {
                    if( true == iterNodes->m_hasLeftBorder )   
                    {
                        headerLength += strlen( tableBorder_G.c_str() );
                    }
                    
                    headerLength += iterNodes->m_maxLength;                    
                }
                    
                if( iterNodes->m_titleLength > level  )
                {
                    m_outStream << iterNodes->m_pTitle[ level ];
                }
                else
                {
                    m_outStream << ' ';
                }
                                
                for(    columnLength = 1;
                        columnLength < iterNodes->m_maxLength;
                        ++columnLength
                )
                {
                    m_outStream << ' ';                    
                }                                                               
            }                
            
            m_outStream << std::endl; 
        }     
    }

    for( unsigned int i = 0; i < headerLength; ++i )
    {
        m_outStream << '-';
    }  
      
    m_outStream << std::endl;
}

std::vector< ColumnCaption > TableHeader::getOrderedColumns()const
{
    std::deque< ColumnCaption > nodes;

    copy( 
        m_topCaptions.begin()
        , m_topCaptions.end()
        , back_inserter( nodes ) 
    );

    int rowCount = getRowCount();//0 means, we have 1 row   

    for( int level = 0; level <= rowCount; ++level )
    {
        //>>create new node list and replace 
        unsigned int size = static_cast<unsigned int>( nodes.size() );
        for( unsigned int i = 0; i < size; ++i )
        {
            //>>get front element
            ColumnCaption& node = nodes.front();                        
            
            //>>If curretn node has not any sub-column, move itself to the end of list 
            //to have the same column order
            if( 0 == node.m_subCaptions.size() )
            {
                //add element to the end of list
                nodes.push_back( node );
                
                //remove itself from begining
                nodes.pop_front();                
            }
            else
            {
                //add sub-columns to the end of list
                copy(
                   node.m_subCaptions.begin()
                   , node.m_subCaptions.end()
                   , back_inserter( nodes )                    
                );
                
                //remove parent from begining
                nodes.pop_front();  
            }
            //<<
        }       
        //<<              
    }  

    return std::vector<ColumnCaption>( nodes.begin(), nodes.end() );
}


std::vector< unsigned int > TableHeader::getTopColumnLengths()const
{
    std::vector< unsigned int > retVector;
    std::vector< ColumnCaption >::const_iterator iter;
    
    for(    iter = m_topCaptions.begin();
            iter != m_topCaptions.end();
            ++iter
    )
    {
        retVector.push_back( iter->getLength() );
    }
    
    return retVector;
}
//<<TableHeader class implementation

//>>DataConverter class implementation
DataConverter::~DataConverter()
{
}

DataConverter::DataConverter()
    : m_dataLength( 0 )
{
}

DataConverter::DataConverter( unsigned int length )
    : m_dataLength( length )
{
}

DataConverter::DataConverter( const DataConverter& obj )
    : m_dataLength( obj.m_dataLength )
{
}

DataConverter& DataConverter::operator= ( const DataConverter& obj )
{
    m_dataLength = obj.m_dataLength;
    return (*this);
}
    
void DataConverter::setDataLength( unsigned int dataLength )
{
    m_dataLength = dataLength;
}

unsigned int DataConverter::getDataLength()const
{
    return m_dataLength;
}
//<<DataConverter class implementation    


//>>DataCellPrinter methods
DataCellPrinter::DataCellPrinter(
    std::ostream& outStream 
    , const ColumnCaption& caption
    , const DataConverter& converter
)
    : m_outStream( outStream )
    //, m_caption( const_cast<ColumnCaption&> ( caption ) )
    , m_converter( const_cast<DataConverter&> ( converter ) )
    , m_printableDataLength( caption.getLength() )
    , m_hasLeftBorder( caption.hasLeftBorder() )
{
}

DataCellPrinter::DataCellPrinter( const DataCellPrinter& obj )
    : m_outStream( obj.m_outStream )
    //, m_caption( obj.m_caption )
    , m_converter( obj.m_converter )
    , m_printableDataLength( obj.m_printableDataLength )
    , m_hasLeftBorder( obj.m_hasLeftBorder )    
{
}


DataCellPrinter& DataCellPrinter::operator= ( const DataCellPrinter& obj )
{
    //m_outStream = obj.m_outStream;
    //m_caption = obj.m_caption;
    m_converter = obj.m_converter;
    m_printableDataLength = obj.m_printableDataLength;
    m_hasLeftBorder = obj.m_hasLeftBorder;
    
    return *this;
}

void DataCellPrinter::display( 
    void* pData
    , unsigned int indexIter
)
{
    unsigned int printableDataLength = m_printableDataLength;// - 1;//-1 to get length w/o column-data space delimiter 

    //>>check, has the column left border, if yes, display it
    if( true == m_hasLeftBorder )
    {        
        copy( tableBorder_G.begin(), tableBorder_G.end() , std::ostream_iterator<char> (m_outStream) );
        printableDataLength -= (unsigned int)tableBorder_G.size();
    }
    
    const std::string& data = m_converter.convert( pData, indexIter );
    unsigned int dataSize = (unsigned int)data.size();

#ifdef DEBUG
    if( printableDataLength < dataSize )
    {
        std::cerr << " WARNING: Invalid data length printableDataLength=" << \
            printableDataLength << " dataLength=" << data.size() << std::endl;
    }
#endif//#ifdef DEBUG

    unsigned int actualDataLength = std::min<unsigned int>( printableDataLength, dataSize );

    //copy data into the stream
    unsigned i;
    for( i = 0; 
         i < actualDataLength;
         ++i
    )
    {
        m_outStream << data[i];
    }

    //copy spaces into the stream
    for( i = 0; 
         i < printableDataLength - actualDataLength;// + 1;
         ++i
    )
    {
        m_outStream << ' ';
    }
    //<<get cel data and display it  
}
//<<DataCellPrinter methods




//>>DataRowPrinter methods
DataRowPrinter::DataRowPrinter(
        std::ostream& outStream
        , const std::vector< ColumnCaption >& columns
        , unsigned int firstIterColumnIndex
        , bool isOneToOne
)
    : m_outStream( outStream )
    , m_iterFirstColumnIndex( firstIterColumnIndex )    
    , m_isOneToOne( isOneToOne )
    , m_iterCount( 0 )
    , m_iterWidth( 0 )
    , m_currAddedColumnIndex( 0 )
    , m_currPrinterIndex( 0 )
    , m_currIterCount( 0 )
    , m_iterInsideWidth( 0 )
{
    m_columns.reserve( columns.size() );
    if( 0 != columns.size() )
    {        
        copy( 
            columns.begin()
            , columns.end()
            , back_inserter( m_columns ) 
        ); 
    }
        
    m_printers.reserve( MUX_SUB_COUMN_COUNT );
}

void DataRowPrinter::addDataColumnPrinter(
    const DataConverter& converter
)
{
    m_printers.push_back( 
        DataCellPrinter( 
            m_outStream
            , m_columns[ m_currAddedColumnIndex++ ] //postfix increment: a) return a value, b)then increment it 
            , converter 
        ) 
    );    
}

void DataRowPrinter::finalize()
{
    unsigned int printerCount = m_printers.size();
    unsigned int columnCount = m_columns.size();
    
    //m_isOneToOne = ( printerCount == columnCount );
    if( false == m_isOneToOne )
    {
        //std::cerr << "DataRowPrinter::finalize(): printerCount=" << printerCount << " columnCount=" << columnCount << " m_iterFirstColumnIndex=" << m_iterFirstColumnIndex << std::endl;
        
        m_iterWidth = printerCount - m_iterFirstColumnIndex;
        m_iterCount = ( columnCount - m_iterFirstColumnIndex ) / ( printerCount - m_iterFirstColumnIndex ); 
            
        if( columnCount < printerCount )
        {
            std::cerr << "DataRowPrinter::finalize(): columnCount < printerCount (" << columnCount << " < " << printerCount << ") "<< std::endl;
            throw int(-1);
        }
        
        if( printerCount <= m_iterFirstColumnIndex  )
        {
            std::cerr << "DataRowPrinter::finalize(): printerCount <= m_iterFirstColumnIndex (" << printerCount << " <= " << m_iterFirstColumnIndex << ") "<< std::endl;        
            throw int(-1);
        }
                 
        if( 0 != ( ( columnCount - m_iterFirstColumnIndex ) % m_iterCount ) )
        {
            std::cerr << "DataRowPrinter::finalize(): 0 != ( columnCount % m_iterCount ) (" << columnCount << " % " <<     m_iterCount << ") "<< std::endl; 
            throw int(-1);
        }                                            
    }  
}

bool DataRowPrinter::display( 
    void* pData
    , unsigned int currIndexIter
)
{ 
    //>>display data
    m_printers[ m_currPrinterIndex ].display( pData, currIndexIter );
    //<<
    

    ++m_currPrinterIndex;    
    if( true == m_isOneToOne )
    {
        if( m_currPrinterIndex >= m_printers.size() )
        {
            m_outStream << std::endl;
            m_currPrinterIndex = 0;
        }
        
        return true;
    }
    else
    {
        if( m_currPrinterIndex > m_iterFirstColumnIndex )
        {
            ++m_iterInsideWidth;
        }        
                
        if ( m_iterInsideWidth >= m_iterWidth )
        {
            m_currPrinterIndex = m_iterFirstColumnIndex;    
            m_iterInsideWidth = 0;
            
            ++m_currIterCount;
            if( m_currIterCount >= m_iterCount )
            {
                m_outStream << std::endl;
                m_currPrinterIndex = 0;
                m_currIterCount = 0;                
            }   
            
            return true;         
        }        
    }

    return false;
}

//<<DataRowPrinter methods
#endif//#if !defined ( sun4 )// The code is only for HSIO support(unde Linux)

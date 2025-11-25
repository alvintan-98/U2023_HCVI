#ifndef HSIO_HARDWARE_PATTERN_HXX
#define HSIO_HARDWARE_PATTERN_HXX

#include <string>
#include <vector>
#include <algorithm>
#include <iostream>

//Include files are located in TableDataPrinter.cxx
const unsigned int UNDEFINED_COLUMN_LENGTH = 0; 
const unsigned int MUX_SUB_COUMN_COUNT = 17;
const std::string tableBorder_G = "|";

class ColumnCaption
{
public:
    friend class IncrementNestedLevels;
    friend class TableHeader;
    
    ~ColumnCaption();
    ColumnCaption( const ColumnCaption& );
    ColumnCaption& operator=( const ColumnCaption& );
    
    ColumnCaption( 
        const char* pTitle
        //max data length for column
        , unsigned int maxDataLength = UNDEFINED_COLUMN_LENGTH
        //display border or not
        , bool hasLeftBorder = false
        , bool isVerticalText = false
    ); 
    
    ColumnCaption( 
        const ColumnCaption& obj
        , const char* pTitle
    );
    
    void addSubCaption( const ColumnCaption& caption );
    
    //the function will output title if m_displayTitle is True, inverse after that
    //the column title will be displayed at left top-most corner
    void display( 
        std::ostream& outStream
        , unsigned int level = 0 
    )const;

    void setDataLength(  unsigned int length );  
    unsigned int getLength()const; 
    bool hasLeftBorder() const;
    bool hasSubColumns() const;

private:   
    std::string m_pTitle;
    unsigned int m_titleLength;
    bool m_hasLeftBorder;
    unsigned int m_maxLength;// == maxDataLength + 1; can not be equal to 1(to have empty title)
    unsigned int m_nestedLevel;
    int m_depth;
    bool m_isVerticalText;

    std::vector< ColumnCaption > m_subCaptions;
};

extern ColumnCaption defaultIndexColumn_G;

//>>Functor object IncrementNestedLevels
class IncrementNestedLevels
{
public:
    void operator() ( 
        ColumnCaption& caption 
    )const
    {
        ++caption.m_nestedLevel;
        
        std::for_each( caption.m_subCaptions.begin(), caption.m_subCaptions.end(), *this );        
    }
};
//<<Functor object 

//>>Functor object IncrementNestedLevels
class PrintHeaderCell 
{
public: 
    PrintHeaderCell( 
        std::ostream& outStream = std::cout
        , unsigned int level = 0
        , bool isCalcLength = false
    )
        : m_outStream( outStream )
        , m_level( level )
        , m_length( 0 )
        , m_isCalcLength( isCalcLength )
    {
    }

    PrintHeaderCell& operator=( const PrintHeaderCell& obj )
    {
        m_length = obj.m_length;

        return *this;
    }

    void operator()( const ColumnCaption& caption )
    {
        caption.display( m_outStream, m_level );

        if( true == m_isCalcLength )
        {
            m_length += caption.getLength();
        }
    }

    unsigned int getHeaderLength()const
    {
        return m_length;
    }
    
private:  
    std::ostream& m_outStream;
    unsigned int m_level;
    unsigned int m_length;
    bool m_isCalcLength;
};
//<<Functor object 

class TableHeader
{
public:
    TableHeader( std::ostream& outStream );
    ~TableHeader();

    //the columns will be displayed in the FIFO order
    void addCaption( const ColumnCaption& caption );

    //the display method iterates on each top-caption(in their sub-captions) and outputs data 
    void display()const;
    
    //returns all columns of last level
    std::vector< ColumnCaption > getOrderedColumns()const;
    std::vector< unsigned int > getTopColumnLengths()const;

private:        
    int getRowCount()const;//should return max-depth of all top-columns
    
    std::ostream& m_outStream;    
    std::vector< ColumnCaption > m_topCaptions;    
};

class DataConverter
{
public:
    DataConverter();
    DataConverter( unsigned int length );
    DataConverter( const DataConverter& obj );
    DataConverter& operator= ( const DataConverter& obj );
    virtual ~DataConverter();
    
    //>>Derive and implement 
    virtual std::string convert( void* pData, unsigned int indexIter ) const = 0; 
    //<<
       
    void setDataLength( unsigned int dataLength );
    unsigned int getDataLength()const;
    
private:    
    unsigned int m_dataLength;    
};

class DataCellPrinter
{
public:
    DataCellPrinter(
        std::ostream& outStream 
        , const ColumnCaption& caption
        , const DataConverter& converter
    );

    DataCellPrinter( const DataCellPrinter& obj );

    DataCellPrinter& operator= ( const DataCellPrinter& obj );

    void display( 
        void* pData
        , unsigned int indexIter
    );

private:
    std::ostream& m_outStream;
    //ColumnCaption m_caption;
    DataConverter& m_converter;
    unsigned int m_printableDataLength;
    bool m_hasLeftBorder;
};

/*
The DataRowPrinter flashes data in row format.
The class assumes that all NON-iteratable columns are located at the beginning and iteratables – at the end of each row
*/
class DataRowPrinter
{
public:
    //Default arguments means that all columns are displayed only once
    DataRowPrinter(
        std::ostream& outStream
        , const std::vector< ColumnCaption >& columns
        , unsigned int firstIterColumnIndex
        , bool isOneToOne
    );

    //Adds column converter
    void addDataColumnPrinter(
        const DataConverter& converter
    );

    /*
    The function validates number of columns and column-convertors.    
    If the number mismatches, exception is thrown.
    */
    void finalize();

    /*
    The function display data in the order they arrive.
    after each display the m_curr... are updated
    */  
     bool display( 
        void* pData
        , unsigned int currIndexIter
    );

private:
    std::ostream& m_outStream;
    std::vector< ColumnCaption > m_columns;
    std::vector< DataCellPrinter > m_printers;    
    
    unsigned int m_iterFirstColumnIndex;    
    bool m_isOneToOne;
    unsigned int m_iterCount;//used only if m_isOneToOne is False
    unsigned int m_iterWidth;//used only if m_isOneToOne is False
    //state members
    unsigned int m_currAddedColumnIndex;//used in addDataColumnPrinter
    unsigned int m_currPrinterIndex;
    unsigned int m_currIterCount;//used only if m_isOneToOne is False
    unsigned int m_iterInsideWidth;//used only if m_isOneToOne is False    
};

#endif//HSIO_HARDWARE_PATTERN_HXX

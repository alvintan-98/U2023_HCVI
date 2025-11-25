#ifndef PIN_BASED_REPORT_HXX
#define PIN_BASED_REPORT_HXX

#include <unistd.h>
#include <sstream>
#include <iostream>
#include <vector>
#include <map>
#include "bits/stl_algo.h"

#include "TableDataPrinter.hxx"
#include "Pgid.hxx"

const unsigned int MAX_PIN_COUNT = 1024;
const unsigned int MASK_10_BIT = 0x3FF; 

typedef enum
{
  DLOG_INDEX = 64
  , PLOG_INDEX = 64
  , SDRAM_INDEX = 0x9FFFFFF //167772159, Sdram size per channel
  , BRAM_INDEX = 0x4FFF //20479, Bram size per channel
  , TX_SEQ_INDEX = 0x400 //1024 segments in TX Segment Definiton RAM
  , RX_SEQ_INDEX = 0x400 //1024 segments in RX Segment Definiton RAM
}MAX_INDEX_VALUE;

unsigned int getDecSymbolCount( unsigned int value );

//>>Utility classes 
class fdoutbuf : public std::streambuf
{   
public:

    //constructor
    fdoutbuf ( int fd ) 
        : m_fd( fd ) 
    {
    }
    
protected:
    // write one character
    virtual int overflow( int c )
    {
        if( c != EOF ) 
        {
            char z = c;
            
            if ( 1 != write( m_fd, &z, 1 ) ) 
            {
                return EOF;
            }
        }
        
        return c;
    }
    
    // write multiple characters
    virtual std::streamsize xsputn (
        const char* s
        , std::streamsize num
    )
    {
        return write( m_fd, s, num );
    }
    
    //>>file descriptor member
    int m_fd;    
    //<<
};
    
class fdostream : public std::ostream 
{
public:
    fdostream ( int fd ) 
        : buf( fd )
        , std::ostream( &buf )
    {
    }
    
protected:
    
    //>>fdoutbuf member
    fdoutbuf buf;    
    //<<
};

//>>Abstract LinkedIndexConverter class definition
class LinkedIndexConverter
{
public:
    virtual unsigned int getIndex( unsigned int data ) = 0;
};
//<<Abstract LinkedIndexConverter class definition

//>>RamRegisters class definition
class RamRegisters
{
public:
    RamRegisters();
    RamRegisters( const RamRegisters& obj );
    ~RamRegisters();
    
    void addIndexReg( int reg );
    void addDataReg( int reg );
    void addDataReg( int reg, std::vector< RamRegisters >& ramRegs );
    void addLinkedIndexConverter( LinkedIndexConverter* pLinkedIndexConverter );

    //>>read interface    
    void read( 
        const int tch
        , const unsigned int indexValue
        , std::vector< unsigned int >& outBuffer 
    )const;
    //<<
    
    //this function is only for PinBasedReport object to backup/restore index-register values 
    void getAllIndexRegs( std::vector< int >& outVector )const;  
    
    //The getLinkedIndex() calculates sub-RamRegisters' index value
    unsigned int getLinkedIndex( unsigned int data )const;
private:    
    
    //this version of getIndexRegs will be called recursivelly for each sub-RamRegisters object
    void getIndexRegs( std::vector< int >& outVector )const;  
    
    std::vector< int > m_indexRegs;
    std::vector< int > m_dataRegs;
    std::vector< int > m_linkedRegs;
    std::map< int, int > m_orderedMap;
    std::vector< std::vector< RamRegisters > > m_linkedRamRegs;
    LinkedIndexConverter* m_pConverter;
};
//<<RamRegisters class definition

class AddressConverter
{
public:
    static unsigned int calcDataLength( unsigned int maxAddressValue );
    static std::string getFormatedData( unsigned int value );
    
private:
    static const char* formatString;    
};

class IndexConverter: public DataConverter, public AddressConverter
{
public:      
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;       
};
//<<Utility classes

//>>Base PinBasedReport class
class PinBasedReport
{
public:
    //>>ctor
    PinBasedReport(
            FILE* pFile
            , ev_RTLS_pin_direction pinDirection
            , const char* pPinGroupStr
            , const char* pStartPosStr
            , const char* pPosCountStr
            , MAX_INDEX_VALUE maxIndex
            , const ColumnCaption& indexColumn
            , const ColumnCaption& piColumnTemplate
            , unsigned int indexIterCount = 1
        );
    //<<
    
    //>> virtual dtor
    virtual ~PinBasedReport() = 0;
    //<<

    //>>the interface to display log data 
    bool DisplayData();
        
protected: 
   
    //>>every derived class should sets its index and data registers
    virtual void setRegs() = 0; 
    //<<    
       
    //>>every derived class should sets data to string converters for each column
    virtual void setConverters() = 0; 
    //<<
                     
    //>>by default getFirstTch will return first HSIO test-channel: HSIO1TXP
    virtual unsigned int getFirstTch() const;
    //<<
    
    //>>by default getPinFomrat will return FMT002
    virtual unsigned int getPinFomrat() const;
    //<<
    
    //>>used by derived classes
    void addConverter( const DataConverter& converter );
    void addIndexReg( int reg );
    void addDataReg( int reg );
    unsigned int getPinCount()const;
    const std::vector< ev_RTLS_pin_direction >& getPinDirections()const;
    //<<    
               
    fdostream m_outStream;     
    RamRegisters m_ramRegisters;        
    //<<used by derived classes
                
private:
    /*>>The setTableConfig() method is responsible for setting table's header and
    column processors. It should be implemented in derived classes.
    In it, the header and row printers should be allocated dynamically and
    added via setTableHeader and setDataRowPrinter methods.
    <<*/
    void setTableConfig( const std::vector< const char* >& pinNames );
    const ColumnCaption& getIndexColumn() const;
    const ColumnCaption buildPinColumn( const char* pinName ) const;
    const IndexConverter& getIndexConverter() const;
    
    //>>setPins calls setTableConfig( pinNames ) of derived class
    bool setPins();
    //<<
           
    //>>display method
    void displayTable();      
    //<<
         
    //>>backup/restore Index-register values
    void backupHWState();
    void restoreHWState()const;
    //<<save/restore
    
    void readPinDataFromHW( int tch, unsigned int index );
    void displayBuffer( unsigned int currIndexIterNumber ) const;
     
    friend class RamRegisters;
    static unsigned int getPositiveEncoded( int pin );    
    static int getNegativeEncoded( unsigned int pin );    
    unsigned int getTchOffset( const EV_Pgid& pin, ev_SiteNumber site ) const;
       
    //>>member variables
    TableHeader* m_pTableHeader;
    DataRowPrinter* m_pDataRowPrinter; 
    ev_RTLS_pin_direction m_pinDirection;
    std::vector< int > m_tchOffsetList;//the vector will hold channel-offsets(non-negative values, kept "int" to reduce changes
    ev_SiteNumber m_activeSite;
    std::vector< unsigned int > m_buffer;
    int m_startPos;
    int m_maxPos;           
    std::vector< int > m_backupIndexRegs;
    std::vector< unsigned int > m_backupIndexValues; 
    //used only dor SDRAM TX or RX converter differensiation
    std::vector< ev_RTLS_pin_direction > m_pinDirs;      
    //>>This is a temporary raw-pin group, created from pin-group expression. 
    //Depending on log type, non-valid pins will be skipped
    EV_Pgid m_rawPinGroup;
    //<<
    unsigned int m_indexIterCount;   
    ColumnCaption m_idxColumn;     
    const ColumnCaption& m_pinColumnTemplate;
    IndexConverter m_indexConverter;   
    //<<member variables
};

typedef std::vector< std::string > SequenceEntry;
typedef std::map< int , SequenceEntry > AddrToEntryMap;

class PinTablePrinter
{
public:
    PinTablePrinter( 
            fdostream& fout
            , const TableHeader& header
        );
    /*
    For each AddrToEntryMap object the PinTablePrinter::operator() will print 
        2. header
        3. data
        4. new line after each table
    */
    void operator() ( std::map< int , SequenceEntry >::const_reference sequenceMapEntryRef );
    
private:
    fdostream& m_fout;
    const TableHeader& m_tableHeader;
};
        
class PinBasedSequencesReport
{
public:
    //>>ctor
    PinBasedSequencesReport(
            FILE* pFile
            , const char* pPinGroupStr
        );
    //<<
    
    //>> virtual dtor
    virtual ~PinBasedSequencesReport();
    //<<

    //>>the interface to display sequence data 
    bool DisplayData();
    
private:           
    
    //>>member variables
    fdostream m_outStream; 
    TableHeader m_tableHeader;
    AddrToEntryMap m_allTxEntries;
    AddrToEntryMap m_allRxEntries;
       
    
    //>>This is a temporary raw-pin group, created from pin-group expression.
    EV_Pgid m_rawPinGroup;
    //<<
    //<<member variables    
};    
//<<Base PinBasedReport class
 
class PinSequencesUtil
{
public: 
    static const char* reportDescription;   
    static const char* seqTypeTxName;
    static const char* seqTypeRxName;
    static const char* seqLabelColumnName;
    static const char* seqTypeColumnName;
    static const char* seqAddrColumnName;
    static const char* seqLengthColumnName;
    
    static const unsigned int SEQ_LABEL_MAX_LENGTH;
    static const unsigned int seqLabelColumnMaxLength;
    static const unsigned int seqPinTypeColumnMaxLength;
    static const unsigned int seqAddressColumnMaxLength;
    static const unsigned int seqLenColumnMaxLength;
    
    static const ColumnCaption seqLabelColumn;
    static const ColumnCaption seqPinTypeColumn;
    static const ColumnCaption seqAddressAddrColumn;
    static const ColumnCaption seqLenColumn;
};

#endif//PIN_BASED_REPORT_HXX

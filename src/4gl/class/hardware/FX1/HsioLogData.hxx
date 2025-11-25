#ifndef HSIO_LOG_DATA_HXX
#define HSIO_LOG_DATA_HXX

#include "PinBasedReport.hxx"

//>>Response log processing classes  
class ResponseHsioLogData : public PinBasedReport
{
public:
    ResponseHsioLogData( 
            FILE* pFile
            , const char* pPinGroupStr
            , const char* pStartPosStr
            , const char* pPosCountStr
        );    
    ~ResponseHsioLogData() {}

protected:
    void setRegs(); 
    void setConverters();
};


//>>Response logconverter classes   
class RX_DataModeConverter : public DataConverter
{
public:
    RX_DataModeConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int indexIter ) const ;
};

class RX_ModeConverter : public DataConverter
{
public:
    RX_ModeConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int indexIter ) const;
};

class RX_TriggerCountConverter: public DataConverter
{
public:
    RX_TriggerCountConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int indexIter ) const;
};

class RX_SegOrderAddrConverter : public DataConverter, public AddressConverter
{
public:
    RX_SegOrderAddrConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int indexIter ) const;
};

class RX_SymCntrConverter : public DataConverter
{
public:
    RX_SymCntrConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int indexIter ) const;
};

class RX_RepeatConverter : public DataConverter
{
public:
    RX_RepeatConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int indexIter ) const;
};

//should be created 4 instances to convert 4 symbols' data: 
//RX_ExpDataConverter(0) - first symbol, ... RX_ExpDataConverter(3) - 4th symbol
class RX_ExpDataConverter : public DataConverter
{
public:
    RX_ExpDataConverter( unsigned symbolNum );
    //>>to put into vector container
    RX_ExpDataConverter( const RX_ExpDataConverter& obj );
    RX_ExpDataConverter& operator= ( const RX_ExpDataConverter& obj );
    //<<
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int indexIter ) const;
private:
    unsigned m_symbolNum;    
};

//should be created 4 instances to convert 4 symbols' data: 
//RX_FailOrRxDataConverter(0) - first symbol, ... RX_FailOrRxDataConverter(3) - 4th symbol
class RX_FailOrRxDataConverter : public DataConverter
{
public:
    RX_FailOrRxDataConverter( unsigned symbolNum );
    //>>to put into vector container
    RX_FailOrRxDataConverter( const RX_FailOrRxDataConverter& obj );
    RX_FailOrRxDataConverter& operator= ( const RX_FailOrRxDataConverter& obj );
    //<<    
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int indexIter ) const;
private:
    unsigned m_symbolNum;    
};
//<<Response logconverter classes

class ResponseLogUtil
{
public:
    static const char* dataLogFormatDescription;   
    static unsigned int dmodColumnLength;
    static unsigned int modColumnLength;
    static unsigned int trgCountColumnLength;
    static unsigned int addrColumnLength;
    static unsigned int lengthColumnLength;
    static unsigned int repeatColumnLength;    
    static unsigned int expColumnLength;
    static unsigned int dataColumnLength;
    
    
    static const ResponseLogUtil& getInstance();    
    const ColumnCaption& buildPinColumnTemplate() const;
        
    const DataConverter& buildDataMode() const;
    const DataConverter& buildMode() const;
    const DataConverter& buildTriggerCount() const;
    const DataConverter& buildSegOrderAddr() const;
    const DataConverter& buildSymCounter() const;
    const DataConverter& buildRepeat() const;
    const DataConverter& buildExp( unsigned symbolNumber ) const;
    const DataConverter& buildFailOrRxData( unsigned symbolNumber ) const;
    
private:
    ResponseLogUtil();
    static ResponseLogUtil m_instance;
    
    const ColumnCaption m_columnDMOD; 
    const ColumnCaption m_columnMOD; 
    const ColumnCaption m_trgCountColumn; 
    const ColumnCaption m_columnSOA;     
    const ColumnCaption m_columnCNT; 
    const ColumnCaption m_columnRPT; 
    ColumnCaption m_columnDATA;    
    ColumnCaption m_pinColumnTemplate;
    
    RX_DataModeConverter m_dmodConv;
    RX_ModeConverter m_modConv;
    RX_TriggerCountConverter m_trgCount;
    RX_SegOrderAddrConverter m_soaConv;
    RX_SymCntrConverter m_symCntConv;
    RX_RepeatConverter m_rptConv; 
    std::vector< RX_ExpDataConverter > m_expConvObjs;    
    std::vector< RX_FailOrRxDataConverter > m_failOrRxDataConvObjs;
};
//<<Response log processing classes


/***************************************************************/
//>>Pattern log processing classes
class PatternHsioLogData : public PinBasedReport
{
public:
    PatternHsioLogData(
            FILE* pFile
            , const char* pPinGroupStr
            , const char* pStartPosStr
            , const char* pPosCountStr    
        );    
    ~PatternHsioLogData() {}

protected:
    void setRegs(); 
    void setConverters();
};

//>>PatternLog converter classes              
class TX_ModeConverter : public DataConverter
{
public:
    TX_ModeConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int indexIter ) const;
};

class TX_TriggerCountConverter : public DataConverter
{
public:
    TX_TriggerCountConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int indexIter ) const;
};

class TX_SegOrderAddrConverter : public DataConverter, public AddressConverter
{
public:
    TX_SegOrderAddrConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int indexIter ) const;
};    

class TX_SymCntrConverter : public DataConverter
{
public:
    TX_SymCntrConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int indexIter ) const;
}; 

class TX_RepeatConverter : public DataConverter
{
public:
    TX_RepeatConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int indexIter ) const;
}; 

class TX_DataConverter : public DataConverter
{
public:    
    TX_DataConverter( unsigned symbolNum );
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int indexIter ) const;
    TX_DataConverter( const TX_DataConverter& obj );
    TX_DataConverter& operator= ( const TX_DataConverter& obj );
    //<<    
private:
    unsigned m_symbolNum;     
};
//<<PatternLog converter classes

//>>PatternLogUtil
class PatternLogUtil
{
public:      
    static const char* patLogFormatDescription;
    
    static const unsigned int modColumnLength;
    static const unsigned int trgCountColumnLength;
    static const unsigned int addrColumnLength;
    static const unsigned int countColumnLength;
    static const unsigned int repeatColumnLength;
    static const unsigned int dataColumnLength;
        
    static const PatternLogUtil& getInstance();        
    //ColumnCaption buildPinColumn( const char* pinName ) const;
    const ColumnCaption& buildPinColumnTemplate() const;
        
    const DataConverter& buildMode() const;
    const DataConverter& buildTrgCnt() const;
    const DataConverter& buildSegOrderAddr() const;
    const DataConverter& buildSymCounter() const;
    const DataConverter& buildRepeat() const;
    const DataConverter& buildData( unsigned symbolNumber ) const;    
    
private:
    PatternLogUtil();
    static PatternLogUtil m_instance;
    
    const ColumnCaption m_columnMOD; 
    const ColumnCaption m_trgCountColumn;
    const ColumnCaption m_columnSOA;     
    const ColumnCaption m_columnCNT; 
    const ColumnCaption m_columnRPT; 
    ColumnCaption m_columnDATA;
    const ColumnCaption m_d0Column;
    const ColumnCaption m_d1Column;
    const ColumnCaption m_d2Column;
    const ColumnCaption m_d3Column;
    ColumnCaption m_pinColumnTemplate;
      
    TX_ModeConverter m_modConv;
    TX_TriggerCountConverter m_trgCountConverter;
    TX_SegOrderAddrConverter m_soaConv;
    TX_SymCntrConverter m_symCntConv;
    TX_RepeatConverter m_rptConv;   
    std::vector< TX_DataConverter > m_dataConvObjs;
};
//<<PatternLogUtil
//<<Pattern log processing classes


/***************************************************************/
//>>BRAM/SDRAM  processing classes
class PatternSdramHsioData : public PinBasedReport
{
public:
    PatternSdramHsioData( 
            FILE* pFile
            , const char* pPinGroupStr
            , const char* pStartPosStr
            , const char* pPosCountStr
        );
    ~PatternSdramHsioData(){}
protected:
    void setRegs(); 
    void setConverters();
};

class PatternTxBramHsioData : public PinBasedReport
{
public:
    PatternTxBramHsioData( 
            FILE* pFile
            , const char* pPinGroupStr
            , const char* pStartPosStr
            , const char* pPosCountStr
        );    
    ~PatternTxBramHsioData(){}
protected:
    void setRegs(); 
    void setConverters();
};

class PatternRxBramHsioData : public PinBasedReport
{
public:
    PatternRxBramHsioData( 
            FILE* pFile
            , const char* pPinGroupStr
            , const char* pStartPosStr
            , const char* pPosCountStr
        );    
    ~PatternRxBramHsioData(){} 
           
protected:
    void setRegs(); 
    void setConverters();
};

//>>BRAM/SDRAM converter classes
class TX_PatternDataConverter : public DataConverter
{
public:    
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int indexIter ) const;
};

class RX_PatternDataConverter : public DataConverter
{
public:    
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int indexIter ) const;
};
//<<BRAM/SDRAM converter classes

class HsioMemoryUtils
{
public:      
    static const char* reportDescription;     
    static TX_PatternDataConverter txSymbConverter;
    static RX_PatternDataConverter rxSymbConverter;
            
    static ColumnCaption indexColumn;
    static unsigned int pinColumnLength;
    static ColumnCaption pinColumnTemplate;
    
};
//<<BRAM/SDRAM  processing classes
/*************************************************/
#endif//#ifndef HSIO_LOG_DATA_HXX

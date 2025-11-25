#ifndef HSIO_SEQUENCER_DATA_HXX
#define HSIO_SEQUENCER_DATA_HXX

#include "PinBasedReport.hxx"

//>>HsioTxSequencerData processng classes
class HsioTxSequencerData : public PinBasedReport
{
public:
    HsioTxSequencerData( 
            FILE* pFile
            , const char* pPinGroupStr
            , const char* pStartPosStr
            , const char* pPosCountStr
        );
    ~HsioTxSequencerData() {}

private:
    void setRegs(); 
    void setConverters();               
};
//<<HsioTxSequencerData class definition

//>>HsioRxSequencerData class definition
class HsioRxSequencerData : public PinBasedReport
{
public:
    HsioRxSequencerData( 
            FILE* pFile
            , const char* pPinGroupStr
            , const char* pStartPosStr
            , const char* pPosCountStr
        );
    ~HsioRxSequencerData () {}

private:
    void setRegs(); 
    void setConverters();               
};
//<<HsioRxSequencerData class definition

//>>HsioSequencerUtil class definition
//>>converter classes
class SeqRepeatConverter : public DataConverter
{
public:
    SeqRepeatConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

class SeqLastConverter : public DataConverter
{
public:
    SeqLastConverter() : DataConverter() {}
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

class SeqAddressConverter : public DataConverter, public AddressConverter
{
public:
    SeqAddressConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

class SeqLengthConverter : public DataConverter
{
public:
    SeqLengthConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

class SeqPlConverter: public DataConverter
{
public:
    SeqPlConverter() : DataConverter() {}
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

class SeqReConverter : public DataConverter
{
public:
    SeqReConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

class SeqJeConverter : public DataConverter
{
public:
    SeqJeConverter() : DataConverter() {}
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

class SeqOobConverter : public DataConverter
{
public:
    SeqOobConverter() : DataConverter() {}
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

class SeqTxSrcConverter : public DataConverter
{
public:
    SeqTxSrcConverter() : DataConverter() {}
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

//>>RX converters

class RxSeqRepeatConverter: public DataConverter
{
public:
    RxSeqRepeatConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

class RxSeqLastConverter : public DataConverter
{
public:
    RxSeqLastConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

class RxSeqAddressConverter : public DataConverter, public AddressConverter
{
public:
    RxSeqAddressConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

class RxSeqLengthConverter : public DataConverter
{
public:
    RxSeqLengthConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};
        
class RxSeqDeConverter: public DataConverter
{
public:
    RxSeqDeConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

class RxSeqDlConverter: public DataConverter
{
public:
    RxSeqDlConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

class RxSeqOobConverter: public DataConverter
{
public:
    RxSeqOobConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

class RxSeqSsConverter: public DataConverter
{
public:
    RxSeqSsConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

class RxSeqMsConverter: public DataConverter
{
public:
    RxSeqMsConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

class RxSeqCaConverter: public DataConverter
{
public:
    RxSeqCaConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

class RxSeqSrcConverter: public DataConverter
{
public:
    RxSeqSrcConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

class RxTrModeConverter: public DataConverter
{
public:
    RxTrModeConverter();
    //implement function to convert data to string
    std::string convert( void* pData, unsigned int ) const;
};

//<<RX converters
//<<converter classes

//>>Definitions of classes derived from the LinkedIndexConverter
class SegDefIdxConverter : public LinkedIndexConverter
{
public:
    unsigned int getIndex( unsigned int data );    
    static SegDefIdxConverter m_instance;
private:
    SegDefIdxConverter();
};

class TxDataSrcIdxConverter : public LinkedIndexConverter
{
public:
    unsigned int getIndex( unsigned int data );    
    static TxDataSrcIdxConverter m_instance;
private:
    TxDataSrcIdxConverter();
};
//<<Definitions of classes derived from the LinkedIndexConverter

class HsioSequencerUtil
{
public: 
    static const char* reportDescription;   
    static HsioSequencerUtil& getInstance();    
    
    static const unsigned int repeatColumnMaxLength;
    static const unsigned int lastColumnMaxLength;
    static const unsigned int lengthColumnMaxLength;
    static const unsigned int dataAddrColumnMaxLength;
    static const unsigned int plColumnMaxLength;
    static const unsigned int reColumnMaxLength;
    static const unsigned int jeColumnMaxLength;
    static const unsigned int oobColumnMaxLength;
    static const unsigned int srcColumnMaxLength;  
    static const unsigned int rxDeColumnMaxLength;
    static const unsigned int rxDlColumnMaxLength;
    static const unsigned int rxSsColumnMaxLength;
    static const unsigned int rxMsColumnMaxLength;
    static const unsigned int rxCaColumnMaxLength;
    static const unsigned int rxTrackColumnMaxLength;
    
    //>>converters
    static const SeqRepeatConverter repeatConverter;
    static const SeqLastConverter lastConverter;
    static const SeqAddressConverter addressConverter;
    static const SeqLengthConverter lengthConverter;    
    static const SeqPlConverter plConverter;  
    static const SeqReConverter reConverter; 
    static const SeqJeConverter jeConverter; 
    static const SeqOobConverter oobConverter; 
    static const SeqTxSrcConverter txSrcConverter; 
    //>>RX converters
    static const RxSeqRepeatConverter rxRepeatConverter;
    static const RxSeqLastConverter rxLastConverter;
    static const RxSeqAddressConverter rxAddressConverter;
    static const RxSeqLengthConverter rxLengthConverter;    
    static const RxSeqDeConverter rxSeqDeConverter;
    static const RxSeqDlConverter rxSeqDlConverter;
    static const RxSeqOobConverter rxSeqOobConverter;
    static const RxSeqSsConverter rxSeqSsConverter;
    static const RxSeqMsConverter rxSeqMsConverter;
    static const RxSeqCaConverter rxSeqCaConverter;
    static const RxSeqSrcConverter rxSeqSrcConverter;
    static const RxTrModeConverter rxTrModeConverter;
    //<<RX converters
    //<<converters
        
    //>>strings
    static const char* booleanTrue;
    static const char* booleanFalse;
    static const char* repeatInfinite;
    static const char* userKeepAlive;
    static const char* halt;
    static const char* txSeqFormatDescription;
    static const char* rxSeqFormatDescription;
    //<<

    /*
    //getPinColumn() creates pin column with its subcolumns
    ColumnCaption getPinColumn( const char* pinName )const;
    ColumnCaption getRxPinColumn( const char* pinName )const;
    */
    
    const ColumnCaption& getTxPinColumnTemplate() const;
    const ColumnCaption& getRxPinColumnTemplate() const;
   
private:
    HsioSequencerUtil();
    static HsioSequencerUtil m_instance;
    
    const ColumnCaption m_repeatColumn;
    const ColumnCaption m_lastColumn;
    const ColumnCaption m_dataAddrColumn;
    const ColumnCaption m_lengthColumn;
    ColumnCaption m_attributeColumn;//we need to add PL, RE, JE, OOB, SRC column to the Attribute column
    const ColumnCaption m_plColumn;
    const ColumnCaption m_reColumn;
    const ColumnCaption m_jeColumn;
    const ColumnCaption m_oobColumn;
    const ColumnCaption m_srcColumn;
    
    ColumnCaption m_rxAttrColumn;
    const ColumnCaption m_rxDeColumn;
    const ColumnCaption m_rxDlColumn;
    const ColumnCaption m_rxSsColumn;
    const ColumnCaption m_rxMsColumn;
    const ColumnCaption m_rxCaColumn;    
    const ColumnCaption m_rxTrackingColumn;
    
    ColumnCaption m_txPinColumnTemplate; 
    ColumnCaption m_rxPinColumnTemplate;
};
#endif//#ifndef HSIO_SEQUENCER_DATA_HXX

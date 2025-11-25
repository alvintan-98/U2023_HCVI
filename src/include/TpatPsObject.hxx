#ifndef TPATP_PS_OBJECT_HXX
#define TPATP_PS_OBJECT_HXX
#include <stdio.h>
#include <tr_typedefs.h>
#include <DiagDatalog.hxx>


class PinScrambler
{
private:
    unsigned int bank0[1024];
    unsigned int bank1[1024];
    int32 pins;
    int32 mode;
    int32 feedback;
    int32 address;
    int32 bank;
    int32 instance;
    int32 feedbackMask;
    boolean OldTpat;
    char name[128];
    ev_tpa_num Tpa;
    DiagDatalog *Dout;
    boolean BitSet( int pos , char *dat );
    void RevByte( unsigned char *swap );
    void ByteSwap( unsigned short int *swap );
    char *SoftDecompress( int Size, char *Data , int *NumberOfVecs );
    boolean TesterAlive;
    
public:
    PinScrambler( int Instance , BaseSymbol* ParmExpr = NULL );
    void SelectPins( int32 );
    void SelectBank( int32 );
    void SelectMode( int32 );
    void SelectFeedback( int32 );
    void InitAddressPtr( int32 );
    void DecompressStream( int , char * );
    void Dump();
    void HardwareDump();
    void Datalog();
    void SoftDecompressStream( int Size, char *CompressedData );    
    void Done();
    void DatalogTester();
    void DmaToTester();
    void CompareBank( int BankNo );
    void Name( const char *string );
};

#endif

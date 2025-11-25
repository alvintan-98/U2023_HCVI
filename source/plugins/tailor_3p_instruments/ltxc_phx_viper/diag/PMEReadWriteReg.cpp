#include <Unison.h>

#include <iostream>
#include <iomanip>
using namespace std;

//#include "ModDemod.h"

/** WARNING **/
//==>1 Unplug RibonCable RX TX Module 
//==>2 Use it only the first time to check Pin Connections
//==>3 Step through this function to toggle the Dpins. 

void PME_RX_TX_CheckPinsConnection() 
{

PinML TCLOCK      = "TCLOCK"   ;   
PinML TDATA       = "TDATA"    ;   
PinML TENABLE     = "TENABLE"  ;     
PinML TSCANOUT    = "TSCANOUT" ;   
PinML TRESET      = "TRESET"   ;  
PinML TRIG        = "TRIG"    ;   

//RX Pins
PinML RCLOCK      = "RCLOCK"   ;   
PinML RDATA       = "RDATA"    ;   
PinML RENABLE     = "RENABLE"  ;     
PinML RSCANOUT    = "RSCANOUT" ;   
PinML RRESET      = "RRESET"   ;  
  

PinML DPins_TXMood = "TCLOCK+TDATA+TENABLE+TSCANOUT+TRESET+TRIG" ;
PinML DPins_RXMood = "RCLOCK+RDATA+RENABLE+RSCANOUT+RRESET+TRIG" ;

//CHECK TXMod Pins
DIGITAL.SetDriveMode( DPins_TXMood, DIGITAL_DRV_MODE_LOW );
DIGITAL.Connect( DPins_TXMood,DIGITAL_DCL_TO_DUT);

DIGITAL.SetVihVil(DPins_TXMood,1.2,0.1) ;

DIGITAL.SetDriveMode( TCLOCK, DIGITAL_DRV_MODE_HIGH ) ;
DIGITAL.SetDriveMode( TCLOCK, DIGITAL_DRV_MODE_LOW  ) ;

DIGITAL.SetDriveMode( TDATA, DIGITAL_DRV_MODE_HIGH ) ;
DIGITAL.SetDriveMode( TDATA, DIGITAL_DRV_MODE_LOW  ) ;

DIGITAL.SetDriveMode( TENABLE, DIGITAL_DRV_MODE_HIGH ) ;
DIGITAL.SetDriveMode( TENABLE, DIGITAL_DRV_MODE_LOW  ) ;

DIGITAL.SetDriveMode( TSCANOUT, DIGITAL_DRV_MODE_HIGH ) ;
DIGITAL.SetDriveMode( TSCANOUT, DIGITAL_DRV_MODE_LOW  ) ;

DIGITAL.SetDriveMode( TRESET, DIGITAL_DRV_MODE_HIGH ) ;
DIGITAL.SetDriveMode( TRESET, DIGITAL_DRV_MODE_LOW  ) ;



DIGITAL.SetDriveState( DPins_TXMood,DIGITAL_DRV_STATE_LOW);


//CHECK RXMod Pins
DIGITAL.SetDriveMode( DPins_RXMood, DIGITAL_DRV_MODE_LOW );
DIGITAL.Connect( DPins_RXMood,DIGITAL_DCL_TO_DUT);

DIGITAL.SetVihVil(DPins_RXMood,1.2,0.1) ;

DIGITAL.SetDriveMode( RCLOCK, DIGITAL_DRV_MODE_HIGH ) ;
DIGITAL.SetDriveMode( RCLOCK, DIGITAL_DRV_MODE_LOW  ) ;

DIGITAL.SetDriveMode( RDATA, DIGITAL_DRV_MODE_HIGH ) ;
DIGITAL.SetDriveMode( RDATA, DIGITAL_DRV_MODE_LOW  ) ;

DIGITAL.SetDriveMode( RENABLE, DIGITAL_DRV_MODE_HIGH ) ;
DIGITAL.SetDriveMode( RENABLE, DIGITAL_DRV_MODE_LOW  ) ;

DIGITAL.SetDriveMode( RSCANOUT, DIGITAL_DRV_MODE_HIGH ) ;
DIGITAL.SetDriveMode( RSCANOUT, DIGITAL_DRV_MODE_LOW  ) ;

DIGITAL.SetDriveMode( RRESET, DIGITAL_DRV_MODE_HIGH ) ;
DIGITAL.SetDriveMode( RRESET, DIGITAL_DRV_MODE_LOW  ) ;

DIGITAL.SetDriveState( DPins_RXMood,DIGITAL_DRV_STATE_LOW);


}


/*
void PME_TXMod_ReadWrite() 
{
BoolM CaptFlag;
UnsignedM1D WriteArrayW(1) ;
UnsignedM1D WriteArrayR(1) ;
UnsignedM1D ReadArray(1) ;
int Xsend = 0b1111000110 ;
WriteArrayW = 0xAAAAAAAA;
WriteArrayR = 0xFFFFFFFF;


StringS ReadPEM_TX = "ReadPEM_TX" ;
StringS WritePEM_TX = "WritePEM_TX" ;

TDATA    = "TDATA"    ;  
std::cout << "TXDATA =" << TDATA << std::endl;
  
    DIGITAL.SetDriveState( DPins_TXMood,DIGITAL_DRV_STATE_LOW);

    DIGITAL.Connect( DPins_TXMood,DIGITAL_DCL_TO_DUT);
    //DIGITAL.SetVihVil(DPins_TXMood,1.2V,0.1V) ;

    DIGITAL.SetDriveMode(DPins_TXMood,DIGITAL_DRV_MODE_PATTERN);
    
    //DIGITAL.ExecutePattern (ReadPEM_TX); 

    DIGITAL.DefineSerialSend (TDATA,"TXModDspSendW","PEMTX_DSPSend",1,10,WORD_LSB_FIRST) ; 
    DIGITAL.DefineSerialSend (TDATA,"TXModDspSendR","PEMTX_DSPSend",1,10,WORD_LSB_FIRST) ; 
    //DIGITAL.DefineSerialSend (TDATA,"DPS_Send",1,10,WORD_MSB_FIRST) ; 
    DIGITAL.LoadSend("TXModDspSendW", WriteArrayW); 
    DIGITAL.LoadSend("TXModDspSendR", WriteArrayR); 
    
    DIGITAL.DefineSerialCapture (TSCANOUT,"TXModDspCap","PEMTX_DSPCap",1,8,WORD_MSB_FIRST) ; 
      
     
    DIGITAL.StartSend   ( "TXModDspSendR" ) ;   
    DIGITAL.StartSend   ( "TXModDspSendW" ) ; 
     
    DIGITAL.StartCapture( "TXModDspCap"  ) ;
    
    DIGITAL.ExecutePattern (ReadPEM_TX); 
    CaptFlag = DIGITAL.WaitForCapture("TXModDspCap");
    
    DIGITAL.ReadCapture("TXModDspCap",ReadArray,UTL_VOID);
    
    DIGITAL.ClearCapture("TXModDspCap");
    DIGITAL.ClearSend("TXModDspSendW");
    DIGITAL.ClearSend("TXModDspSendR");
  
    
}
*/


StringS ConvHexToBin(UnsignedS HexData,IntS HexDataBitSize)
{

    UnsignedS ConvBin;
    IntS Modnum;
    StringS MyStr;
    
    ConvBin =CONV.FlipBits(HexData,HexDataBitSize-1,0); 
    for(IntS i=0; i<HexDataBitSize; ++i)
    {
        Modnum = ConvBin%2 ;
        ConvBin = ConvBin>>1 ;
        MyStr= MyStr+Modnum;
    }

return MyStr;
}


UnsignedS FormatDSPsend( UnsignedS Data, UnsignedS Byte, UnsignedS FormatData )
{
    UnsignedS DataFlip = CONV.FlipBits(Data,7,0);
    UnsignedS ByteFlip = CONV.FlipBits(Byte,3,0);
    UnsignedS DataFormat= (DataFlip<<4) | ByteFlip ;

//    cout <<"DATA           "<<setw(12)<<hex<<Data       <<dec<<" = " << ConvHexToBin(Data,8)        <<endl ;
//    cout <<"BYTE           "<<setw(12)<<hex<<Byte       <<dec<<" = " << ConvHexToBin(Byte,4)        <<endl ;
//    cout <<"FLIP_DATA      "<<setw(12)<<hex<<DataFlip   <<dec<<" = " << ConvHexToBin(DataFlip,8)    <<endl ;
//    cout <<"FLIP_BYTE      "<<setw(12)<<hex<<ByteFlip   <<dec<<" = " << ConvHexToBin(ByteFlip,4)    <<endl ;
//    cout <<"DATA_BYTE_SEND "<<setw(12)<<hex<<DataFormat <<dec<<" = " << ConvHexToBin(DataFormat,12) <<endl ;  
    
    return (DataFormat);
 
}


void PEM_TXMod_Write ( UnsignedS Byte,UnsignedS Data) 
{

    PinML TCLOCK      = "TCLOCK"   ;   
    PinML TDATA       = "TDATA"    ;   
    PinML TENABLE     = "TENABLE"  ;     
    PinML TSCANOUT    = "TSCANOUT" ;   
    PinML TRESET      = "TRESET"   ;  
    PinML TRIG        = "TRIG"    ;  

    PinML DPins_TXMood = "TCLOCK+TDATA+TENABLE+TSCANOUT+TRESET+TRIG" ;

    UnsignedM1D WriteArrayW(1) ;
    UnsignedS DF;
    UnsignedS DataFormat = FormatDSPsend( Data,Byte,DF);   
    WriteArrayW.SetValue(0, DataFormat);


    StringS WritePEM_TX = "Write_PEM_TX" ;

   
    //DIGITAL.SetDriveState( DPins_TXMood,DIGITAL_DRV_STATE_LOW);
    DIGITAL.Connect( DPins_TXMood,DIGITAL_DCL_TO_DUT);
    //DIGITAL.SetDriveMode(DPins_TXMood,DIGITAL_DRV_MODE_PATTERN); 

    DIGITAL.DefineSerialSend (TDATA,"TXModDspSendW","PEMTX_DSPSend",1,12,WORD_MSB_FIRST) ; 
    DIGITAL.LoadSend("TXModDspSendW", WriteArrayW);         
    DIGITAL.StartSend   ( "TXModDspSendW" ) ; 
    
    DIGITAL.ExecutePattern (WritePEM_TX); 
    
    // stop here to perform WaveformCapture
    RunTime.Breakpoint("AfterTest","After Test");

    //DIGITAL.ClearSend("TXModDspSendW");
//    cout << "\n---------------------------------- TRANSMIT PEM --------------------------------------- " <<endl;
//    cout << "PEM_TX_WRITE ==> " <<endl;
//    cout <<"BYTE           "<<setw(12)<<hex<<Byte       <<dec<<" = " << ConvHexToBin(Byte,4)        <<endl ;
//    cout <<"DATA           "<<setw(12)<<hex<<Data       <<dec<<" = " << ConvHexToBin(Data,8)        <<endl ;
//    

}


UnsignedM PEM_TXMod_Read ( UnsignedS Byte) 
{

PinML TCLOCK      = "TCLOCK"   ;   
PinML TDATA       = "TDATA"    ;   
PinML TENABLE     = "TENABLE"  ;     
PinML TSCANOUT    = "TSCANOUT" ;   
PinML TRESET      = "TRESET"   ;  
PinML TRIG        = "TRIG"    ;  
BoolM CaptFlag;

PinML DPins_TXMood = "TCLOCK+TDATA+TENABLE+TSCANOUT+TRESET+TRIG" ;

UnsignedM1D WriteArray(1) ;
UnsignedM1D ReadArray;

//WriteArray = 0x2;
//WriteArray = Byte;
   WriteArray.SetValue(0, Byte);

StringS ReadPEM_TX = "Read_PEM_TX" ;

  
    //DIGITAL.SetDriveState( DPins_TXMood,DIGITAL_DRV_STATE_LOW);
    DIGITAL.Connect( DPins_TXMood,DIGITAL_DCL_TO_DUT);
    
//    DIGITAL.SetDriveMode(TRESET,DIGITAL_DRV_MODE_HIGH);
//    TIME.Wait(10ms);
//    DIGITAL.SetDriveMode(TRESET,DIGITAL_DRV_MODE_LOW);
//    TIME.Wait(10ms);
    
    //DIGITAL.SetDriveMode(DPins_TXMood,DIGITAL_DRV_MODE_PATTERN);
 
    DIGITAL.DefineSerialSend (TDATA,"TXModDspSendR","PEMTX_DSPSend",1,4,WORD_LSB_FIRST) ; 
    DIGITAL.LoadSend("TXModDspSendR", WriteArray); 
    DIGITAL.DefineSerialCapture (TSCANOUT,"TXModDspCapR","PEMTX_DSPCap",1,8,WORD_LSB_FIRST) ; 
    DIGITAL.StartSend   ( "TXModDspSendR" ) ;   
    DIGITAL.StartCapture( "TXModDspCapR"  ) ;
    TIME.Wait(0.01) ;
    
    DIGITAL.ExecutePattern (ReadPEM_TX);
    TIME.Wait(0.01);
    CaptFlag = DIGITAL.WaitForCapture("TXModDspCapR");
    if(CaptFlag.AnyEqual(true)) { std::cout << " CaptureFail" <<std::endl; }

    UnsignedM Offset = 1;
    UnsignedS Wordcount = 1;
    
    DIGITAL.ReadCapture("TXModDspCapR",ReadArray,UTL_VOID);
    // DIGITAL.ReadCapture("TXModDspCapR", Offset, Wordcount, ReadArray ,UTL_VOID);
    
   // stop here to perform WaveformCapture
   RunTime.Breakpoint("AfterTest","After Test");
    
    DIGITAL.ClearCapture("TXModDspCapR");

    DIGITAL.ClearSend("TXModDspSendR");
    
//    cout << " " <<endl;
//    cout << "PEM_TX_READ <== " <<endl;
//    cout << "BYTE = "<<setw(15)<<hex<<Byte     << dec <<" = "<<ConvHexToBin(Byte,4)<<endl;
//    cout << "DATA = "<<setw(12)<<hex<<ReadArray<< dec <<" = "<<ConvHexToBin(ReadArray[SITE_1][0],8)<<endl;
//    cout << "------------------------------------------------------------------------- " <<endl;
//    
    return(ReadArray[0]);
    
}   


void PEM_RXMod_Write ( UnsignedS Byte,UnsignedS Data) 
{

    PinML RCLOCK      = "RCLOCK"   ;   
    PinML RDATA       = "RDATA"    ;   
    PinML RENABLE     = "RENABLE"  ;     
    PinML RSCANOUT    = "RSCANOUT" ;   
    PinML RRESET      = "RRESET"   ;  
    PinML TRIG        = "TRIG"    ;  

    PinML DPins_RXMood = "RCLOCK+RDATA+RENABLE+RSCANOUT+RRESET+TRIG" ;

    UnsignedM1D WriteArrayW(1) ;
    UnsignedS DF;
    UnsignedS DataFormat = FormatDSPsend( Data,Byte,DF);
  
    
    WriteArrayW.SetValue(0, DataFormat);


    StringS WritePEM_RX = "Write_PEM_RX" ;

   
    DIGITAL.SetDriveState( DPins_RXMood,DIGITAL_DRV_STATE_LOW);
    DIGITAL.Connect( DPins_RXMood,DIGITAL_DCL_TO_DUT);
   //DIGITAL.SetDriveMode(DPins_RXMood,DIGITAL_DRV_MODE_PATTERN); 

    DIGITAL.DefineSerialSend (RDATA,"RXModDspSendW","PEMRX_DSPSend",1,12,WORD_MSB_FIRST) ; 
    DIGITAL.LoadSend("RXModDspSendW", WriteArrayW);         
    DIGITAL.StartSend   ( "RXModDspSendW" ) ; 
    
    DIGITAL.ExecutePattern (WritePEM_RX); 
    
    // stop here to perform WaveformCapture
    RunTime.Breakpoint("AfterTest","After Test");

    //DIGITAL.ClearSend("TXModDspSendW");
//    cout << "\n--------------------------------- RECIEVE PME ---------------------------------------- " <<endl;
//    cout << "PEM_RX_WRITE ==> " <<endl;
//    cout <<"BYTE           "<<setw(12)<<hex<<Byte       <<dec<<" = " << ConvHexToBin(Byte,4)        <<endl ;
//    cout <<"DATA           "<<setw(12)<<hex<<Data       <<dec<<" = " << ConvHexToBin(Data,8)        <<endl ;
//    
    
}


UnsignedM PEM_RXMod_Read ( UnsignedS Byte) 
{
PinML RCLOCK      = "RCLOCK"   ;   
PinML RDATA       = "RDATA"    ;   
PinML RENABLE     = "RENABLE"  ;     
PinML RSCANOUT    = "RSCANOUT" ;   
PinML RRESET      = "RRESET"   ;  
PinML TRIG        = "TRIG"    ;  
BoolM CaptFlag;

PinML DPins_TXMood = "RCLOCK+RDATA+RENABLE+RSCANOUT+RRESET+TRIG" ;

UnsignedM1D WriteArray(1) ;
UnsignedM1D ReadArray;

//WriteArray = 0x2;
//WriteArray = Byte;
   WriteArray.SetValue(0, Byte);

StringS ReadPEM_TX = "Read_PEM_RX" ;

  
    //DIGITAL.SetDriveState( DPins_TXMood,DIGITAL_DRV_STATE_LOW);
    DIGITAL.Connect( DPins_TXMood,DIGITAL_DCL_TO_DUT);
    
    //    DIGITAL.SetDriveMode(TRESET,DIGITAL_DRV_MODE_HIGH);
    //    TIME.Wait(10ms);
    //    DIGITAL.SetDriveMode(TRESET,DIGITAL_DRV_MODE_LOW);
    //    TIME.Wait(10ms);
    
    //DIGITAL.SetDriveMode(DPins_TXMood,DIGITAL_DRV_MODE_PATTERN);
 
    DIGITAL.DefineSerialSend (RDATA,"RXModDspSendR","PEMRX_DSPSend",1,4,WORD_LSB_FIRST) ; 
    DIGITAL.LoadSend("RXModDspSendR", WriteArray); 
    DIGITAL.DefineSerialCapture (RSCANOUT,"RXModDspCapR","PEMRX_DSPCap",1,8,WORD_LSB_FIRST) ; 
    DIGITAL.StartSend   ( "RXModDspSendR" ) ;   
    DIGITAL.StartCapture( "RXModDspCapR"  ) ;
    TIME.Wait(0.01) ;
    
    DIGITAL.ExecutePattern (ReadPEM_TX);
    TIME.Wait(0.01);
    CaptFlag = DIGITAL.WaitForCapture("RXModDspCapR");
    if(CaptFlag.AnyEqual(true)) { std::cout << " CaptureFail" <<std::endl; }

    UnsignedM Offset = 1;
    UnsignedS Wordcount = 1;
    
    DIGITAL.ReadCapture("RXModDspCapR",ReadArray,UTL_VOID);
    // DIGITAL.ReadCapture("TXModDspCapR", Offset, Wordcount, ReadArray ,UTL_VOID);

    
   // stop here to perform WaveformCapture
   RunTime.Breakpoint("AfterTest","After Test");
    
    DIGITAL.ClearCapture("RXModDspCapR");

    DIGITAL.ClearSend("RXModDspSendR");
//       
//    cout << " " <<endl;
//    cout << "PEM_RX_READ <== " <<endl;
//    cout << "BYTE = "<<setw(15)<<hex<<Byte     << dec <<" = "<<ConvHexToBin(Byte,4)<<endl;
//    cout << "DATA = "<<setw(12)<<hex<<ReadArray<< dec <<" = "<<ConvHexToBin(ReadArray[SITE_1][0],8)<<endl;
//    cout << "------------------------------------------------------------------------- " <<endl;
//    
    return(ReadArray[0]);
    
}  


void ReadWriteCheck_PME_TX()
{

PEM_TXMod_Write(0x0,0x00) ; 
PEM_TXMod_Read (0x0)      ;

PEM_TXMod_Write(0x1,0x00) ; 
PEM_TXMod_Read (0x1)      ;

PEM_TXMod_Write(0x2,0xF0) ; 
PEM_TXMod_Read (0x2)      ;

PEM_TXMod_Write(0x3,0x1F) ; 
PEM_TXMod_Read (0x3)      ;

PEM_TXMod_Write(0x4,0x3E) ; 
PEM_TXMod_Read (0x4)      ;

PEM_TXMod_Write(0x5,0xF4) ; 
PEM_TXMod_Read (0x5)      ;

PEM_TXMod_Write(0x6,0x8F) ; 
PEM_TXMod_Read (0x6)      ;

PEM_TXMod_Write(0x7,0xFF) ; 
PEM_TXMod_Read (0x7)      ;

PEM_TXMod_Write(0x8,0x3F) ; 
PEM_TXMod_Read (0x8)      ;

PEM_TXMod_Write(0x9,0x88) ; 
PEM_TXMod_Read (0x9)      ;

PEM_TXMod_Write(0xA,0xF0) ; 
PEM_TXMod_Read (0xA)      ;

PEM_TXMod_Write(0xB,0xFF) ; 
PEM_TXMod_Read (0xB)      ;

PEM_TXMod_Write(0xC,0x5F) ; 
PEM_TXMod_Read (0xC)      ;

PEM_TXMod_Write(0xD,0x80) ; 
PEM_TXMod_Read (0xD)      ;

PEM_TXMod_Write(0xE,0x74) ; 
PEM_TXMod_Read (0xE)      ;
 
     

//VSA.HW.SourceCw("RF_SRC_TX",4,289285714.285714) ;
TIME.Wait(1.0) ;

PEM_TXMod_Read (0xF)       ;
//VSA.HW.Terminate("RF_SRC_TX") ;
}


void ReadWriteCheck_PME_RX()
{

PEM_RXMod_Write(0x0,0x00) ; 
PEM_RXMod_Read (0x0)      ;

PEM_RXMod_Write(0x1,0x00) ; 
PEM_RXMod_Read (0x1)      ;

PEM_RXMod_Write(0x2,0x00) ; 
PEM_RXMod_Read (0x2)      ;

PEM_RXMod_Write(0x3,0x03) ; 
PEM_RXMod_Read (0x3)      ;

PEM_RXMod_Write(0x4,0x9E) ; 
PEM_RXMod_Read (0x4)      ;

PEM_RXMod_Write(0x5,0xDF) ; 
PEM_RXMod_Read (0x5)      ;

PEM_RXMod_Write(0x6,0xC7) ; 
PEM_RXMod_Read (0x6)      ;

PEM_RXMod_Write(0x7,0x90) ; 
PEM_RXMod_Read (0x7)      ;

PEM_RXMod_Write(0x8,0xE0) ; 
PEM_RXMod_Read (0x8)      ;

PEM_RXMod_Write(0x9,0x00) ; 
PEM_RXMod_Read (0x9)      ;

PEM_RXMod_Write(0xA,0xF2) ; 
PEM_RXMod_Read (0xA)      ;

PEM_RXMod_Write(0xB,0xFF) ; 
PEM_RXMod_Read (0xB)      ;

PEM_RXMod_Write(0xC,0x5F) ; 
PEM_RXMod_Read (0xC)      ;

PEM_RXMod_Write(0xD,0x80) ; 
PEM_RXMod_Read (0xD)      ;

PEM_RXMod_Write(0xE,0x76) ; 
PEM_RXMod_Read (0xE)      ;

     

//VSA.HW.SourceCw("RF_SRC_RX",4,289285714.285714) ;
TIME.Wait(1.0) ;

PEM_RXMod_Read (0xF)       ;
//VSA.HW.Terminate("RF_SRC_RX") ;
}


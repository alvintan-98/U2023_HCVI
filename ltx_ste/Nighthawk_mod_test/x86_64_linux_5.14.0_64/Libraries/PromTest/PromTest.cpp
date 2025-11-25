#include "Unison.h"
#include <UnisonIncludeDiag.h>
#include <math.h>



TMResultM SynthIdPromRead(UnsignedS nhBox){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

   StringS dlogString;
    FloatS  dlogValue;
    StringS SynPartNumber, SynSerialNumber, SynRevision;
    
    RFBrickS  nhBrick;
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }

    
    RFDIAG.GetNighthawkSynBoardInfo(nhBrick, SynPartNumber, SynSerialNumber, SynRevision);
    DLOG.Text("Nighthawk Synthesizer Part   Number " + SynPartNumber);    
    DLOG.Text("Nighthawk Synthesizer Serial Number " + SynSerialNumber);    
    DLOG.Text("Nighthawk Synthesizer Revision " + SynRevision); 
    
        DLOG.Text(" "); 
    
    return TestResult; 
}

TMResultM SynthIdPromWrite(StringS setPartNumber, StringS setSerialNumber, StringS setRevision, UnsignedS nhBox){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

   StringS dlogString;
    FloatS  dlogValue;
    //StringS SynPartNumber, SynSerialNumber, SynRevision;
    
    RFBrickS  nhBrick;
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }

    
    RFDIAG.SetNighthawkSynBoardInfo(nhBrick,setPartNumber, setSerialNumber,setRevision );
    DLOG.Text("Nighthawk Synthesizer Part   Number " + setPartNumber);    
    DLOG.Text("Nighthawk Synthesizer Serial Number " + setSerialNumber);    
    DLOG.Text("Nighthawk Synthesizer Revision " + setRevision); 
    
        DLOG.Text(" "); 
    
    return TestResult; 
}
TMResultM SrcIdPromRead(UnsignedS nhBox){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

   StringS dlogString;
   FloatS  dlogValue;
   StringS SrcPartNumber, SrcSerialNumber, SrcRevision;
   
    RFBrickS  nhBrick;
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }

     
	  RFDIAG.GetNighthawkSrcBoardInfo(nhBrick, SrcPartNumber, SrcSerialNumber, SrcRevision);
    DLOG.Text("Nighthawk Source      Part   Number " + SrcPartNumber);    
    DLOG.Text("Nighthawk Source      Serial Number " + SrcSerialNumber);    
    DLOG.Text("Nighthawk Source      Revision " + SrcRevision);
    
    DLOG.Text(" "); 
    
    return TestResult; 
}

TMResultM SrcIdPromWrite(StringS setPartNumber, StringS setSerialNumber, StringS setRevision, UnsignedS nhBox){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

   StringS dlogString;
   FloatS  dlogValue;
   //StringS SrcPartNumber, SrcSerialNumber, SrcRevision;
   
    RFBrickS  nhBrick;
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }
  
	  RFDIAG.SetNighthawkSrcBoardInfo(nhBrick, setPartNumber, setSerialNumber, setRevision);
    DLOG.Text("Nighthawk Source      Part   Number " + setPartNumber);    
    DLOG.Text("Nighthawk Source      Serial Number " + setSerialNumber);    
    DLOG.Text("Nighthawk Source      Revision " + setRevision);
    
        DLOG.Text(" "); 
    
    return TestResult; 
}

TMResultM RcvIdPromRead(UnsignedS nhBox){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

   StringS dlogString;
   FloatS  dlogValue;
   StringS RecvPartNumber, RecvSerialNumber, RecvRevision;
   
   
    RFBrickS  nhBrick;
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }

    RFDIAG.GetNighthawkRecvBoardInfo(nhBrick, RecvPartNumber, RecvSerialNumber, RecvRevision);
    DLOG.Text("Nighthawk Receive     Part   Number " + RecvPartNumber);    
    DLOG.Text("Nighthawk Receive     Serial Number " + RecvSerialNumber);    
    DLOG.Text("Nighthawk Receive     Revision " + RecvRevision);
     
    DLOG.Text(" "); 
    
    
    
    return TestResult; 
}

TMResultM RcvIdPromWrite(StringS setPartNumber, StringS setSerialNumber, StringS setRevision, UnsignedS nhBox){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

   StringS dlogString;
   FloatS  dlogValue;
   //StringS RecvPartNumber, RecvSerialNumber, RecvRevision;
   
    RFBrickS  nhBrick;
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }

    
    RFDIAG.SetNighthawkRecvBoardInfo(nhBrick,setPartNumber, setSerialNumber,setRevision );
    DLOG.Text("Nighthawk Receive     Part   Number " + setPartNumber);    
    DLOG.Text("Nighthawk Receive     Serial Number " + setSerialNumber);    
    DLOG.Text("Nighthawk Receive     Revision " + setRevision);
     
    DLOG.Text(" "); 
    
    
    
    return TestResult; 
}

TMResultM DigIdPromRead(UnsignedS nhBox){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

   StringS dlogString;
   FloatS  dlogValue;
   StringS DigPartNumber, DigSerialNumber, DigRevision;
   
    RFBrickS  nhBrick;
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }

    RFDIAG.GetNighthawkDigBoardInfo(nhBrick, DigPartNumber, DigSerialNumber, DigRevision);
    DLOG.Text("Nighthawk Digitizer   Part   Number " + DigPartNumber);    
    DLOG.Text("Nighthawk Digitizer   Serial Number " + DigSerialNumber);   
    DLOG.Text("Nighthawk Digitizer   Revision " + DigRevision);
    
    DLOG.Text(" "); 
    
    
    
    return TestResult; 
}

TMResultM DigIdPromWrite(StringS setPartNumber, StringS setSerialNumber, StringS setRevision, UnsignedS nhBox){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

   StringS dlogString;
   FloatS  dlogValue;
   //StringS DigPartNumber, DigSerialNumber, DigRevision;
   
   
    RFBrickS  nhBrick;
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }

    
    RFDIAG.SetNighthawkDigBoardInfo(nhBrick,setPartNumber, setSerialNumber,setRevision );
    DLOG.Text("Nighthawk Digitizer   Part   Number " + setPartNumber);    
    DLOG.Text("Nighthawk Digitizer   Serial Number " + setSerialNumber);   
    DLOG.Text("Nighthawk Digitizer   Revision " + setRevision);
    
    DLOG.Text(" "); 
    
    
    
    return TestResult; 
}


TMResultM ClockBoardIdPromRead(UnsignedS nhBox){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

   StringS dlogString;
    FloatS  dlogValue;
    StringS ClkBdPartNumber, ClkBdSerialNumber, ClkBdRevision;
    
    RFBrickS  nhBrick;
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }

    //SetNighthawkClockBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
    RFDIAG.GetNighthawkClockBoardInfo(nhBrick, ClkBdPartNumber, ClkBdSerialNumber, ClkBdRevision);
    DLOG.Text("Nighthawk Clock Board Part   Number " + ClkBdPartNumber);    
    DLOG.Text("Nighthawk Clock Board Serial Number " + ClkBdSerialNumber);    
    DLOG.Text("Nighthawk Clock Board Revision " + ClkBdRevision); 
    
        DLOG.Text(" "); 
    
    return TestResult; 
}

TMResultM ClockBoardIdPromWrite(StringS setPartNumber, StringS setSerialNumber, StringS setRevision, UnsignedS nhBox){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

   StringS dlogString;
    FloatS  dlogValue;
    //StringS SynPartNumber, SynSerialNumber, SynRevision;
    
    RFBrickS  nhBrick;
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }

    
    RFDIAG.SetNighthawkClockBoardInfo(nhBrick,setPartNumber, setSerialNumber,setRevision );
    DLOG.Text("Nighthawk Clock Board Part   Number " + setPartNumber);    
    DLOG.Text("Nighthawk Clock Board Serial Number " + setSerialNumber);    
    DLOG.Text("Nighthawk Clock Board Revision " + setRevision); 
    
        DLOG.Text(" "); 
    
    return TestResult; 
}

TMResultM LEDIdPromRead(UnsignedS nhBox){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

   StringS dlogString;
    FloatS  dlogValue;
    StringS LEDPartNumber, LEDSerialNumber, LEDRevision;
    
    RFBrickS  nhBrick;
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }

    //SetNighthawkClockBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
    RFDIAG.GetNighthawkLEDBoardInfo(nhBrick, LEDPartNumber, LEDSerialNumber, LEDRevision);
    DLOG.Text("Nighthawk LED Board Part   Number " + LEDPartNumber);    
    DLOG.Text("Nighthawk LED Board Serial Number " + LEDSerialNumber);    
    DLOG.Text("Nighthawk LED Board Revision " + LEDRevision); 
    
        DLOG.Text(" "); 
    
    return TestResult; 
}

TMResultM LEDIdPromWrite(StringS setPartNumber, StringS setSerialNumber, StringS setRevision, UnsignedS nhBox){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

   StringS dlogString;
    FloatS  dlogValue;
    //StringS SynPartNumber, SynSerialNumber, SynRevision;
    
    RFBrickS  nhBrick;
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }

    
    RFDIAG.SetNighthawkLEDBoardInfo(nhBrick,setPartNumber, setSerialNumber,setRevision );
    DLOG.Text("Nighthawk LED Board Part   Number " + setPartNumber);    
    DLOG.Text("Nighthawk LED Board Serial Number " + setSerialNumber);    
    DLOG.Text("Nighthawk LED Board Revision " + setRevision); 
    
        DLOG.Text(" "); 
    
    return TestResult; 
}


TMResultM AWGIdPromRead(UnsignedS nhBox){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

   StringS dlogString;
    FloatS  dlogValue;
    StringS AWGPartNumber, AWGSerialNumber, AWGRevision;
    
    RFBrickS  nhBrick;
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }

    //SetNighthawkClockBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
    RFDIAG.GetNighthawkAWGBoardInfo(nhBrick, AWGPartNumber, AWGSerialNumber, AWGRevision);
    DLOG.Text("Nighthawk AWG Board Part   Number " + AWGPartNumber);    
    DLOG.Text("Nighthawk AWG Board Serial Number " + AWGSerialNumber);    
    DLOG.Text("Nighthawk AWG Board Revision " + AWGRevision); 
    
        DLOG.Text(" "); 
    
    return TestResult; 
}

TMResultM AWGIdPromWrite(StringS setPartNumber, StringS setSerialNumber, StringS setRevision, UnsignedS nhBox){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

   StringS dlogString;
    FloatS  dlogValue;
    //StringS SynPartNumber, SynSerialNumber, SynRevision;

    RFBrickS  nhBrick;
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }
    
    RFDIAG.SetNighthawkAWGBoardInfo(nhBrick,setPartNumber, setSerialNumber,setRevision );
    DLOG.Text("Nighthawk AWG Board Part   Number " + setPartNumber);    
    DLOG.Text("Nighthawk AWG Board Serial Number " + setSerialNumber);    
    DLOG.Text("Nighthawk AWG Board Revision " + setRevision); 
    
        DLOG.Text(" "); 
    
    return TestResult; 
}

TMResultM BaseBoardIdPromRead(UnsignedS nhBox){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

   StringS dlogString;
    FloatS  dlogValue;
    StringS BaseBoardPartNumber, BaseBoardSerialNumber, BaseBoardRevision;
    
    RFBrickS  nhBrick;
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }

    //SetNighthawkClockBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
    RFDIAG.GetNighthawkBaseBoardInfo(nhBrick, BaseBoardPartNumber, BaseBoardSerialNumber, BaseBoardRevision);
    DLOG.Text("Nighthawk Base Board Part   Number " + BaseBoardPartNumber);    
    DLOG.Text("Nighthawk Base Board Serial Number " + BaseBoardSerialNumber);    
    DLOG.Text("Nighthawk Base Board Revision " + BaseBoardRevision); 
    
        DLOG.Text(" "); 
    
    return TestResult; 
}

TMResultM BaseBoardPromWrite(StringS setPartNumber, StringS setSerialNumber, StringS setRevision, UnsignedS nhBox){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

   StringS dlogString;
    FloatS  dlogValue;
    //StringS SynPartNumber, SynSerialNumber, SynRevision;
    
    RFBrickS  nhBrick;
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }

    
    RFDIAG.SetNighthawkBaseBoardInfo(nhBrick,setPartNumber, setSerialNumber,setRevision );
    DLOG.Text("Nighthawk Base Board Part   Number " + setPartNumber);    
    DLOG.Text("Nighthawk Base Board Serial Number " + setSerialNumber);    
    DLOG.Text("Nighthawk Base Board Revision " + setRevision); 
    
        DLOG.Text(" "); 
    
    return TestResult; 
}

TMResultM NHUnitIdPromRead(UnsignedS nhBox){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

   StringS dlogString;
    FloatS  dlogValue;
    StringS NHUnitPartNumber, NHUnitSerialNumber, NHUnitRevision;

RFBrickS  nhBrick;
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }
    //SetNighthawkClockBoardInfo(const RFBrickS& Brick, StringS& PartNumber, StringS& SerialNumber, StringS& Revision);
    RFDIAG.GetNighthawkUnitInfo(nhBrick, NHUnitPartNumber, NHUnitSerialNumber, NHUnitRevision);
    DLOG.Text("Nighthawk Base Board Part   Number " + NHUnitPartNumber);    
    DLOG.Text("Nighthawk Base Board Serial Number " + NHUnitSerialNumber);    
    DLOG.Text("Nighthawk Base Board Revision " + NHUnitRevision); 
    
        DLOG.Text(" "); 
    
    return TestResult; 
}

TMResultM NHUnitPromWrite(StringS setPartNumber, StringS setSerialNumber, StringS setRevision, UnsignedS nhBox){

    TMResultM   TestResult     = TM_PASS;
    BoolM       TestFailed     = false;

   StringS dlogString;
    FloatS  dlogValue;
    //StringS SynPartNumber, SynSerialNumber, SynRevision;
    //UnsignedS nhBox = 2;
    RFBrickS  nhBrick;
    if(nhBox==1){
    nhBrick = RF_BRICK_1;
    }
    else if(nhBox==2){
    nhBrick = RF_BRICK_2;
    }
    
   
    RFDIAG.SetNighthawkUnitInfo(nhBrick,setPartNumber, setSerialNumber,setRevision );
    //RFDIAG.SetNighthawkUnitInfo(RF_BRICK_2,setPartNumber, setSerialNumber,setRevision );
    DLOG.Text("Nighthawk Base Board Part   Number " + setPartNumber);    
    DLOG.Text("Nighthawk Base Board Serial Number " + setSerialNumber);    
    DLOG.Text("Nighthawk Base Board Revision " + setRevision); 
    
        DLOG.Text(" "); 
    
    return TestResult; 
}

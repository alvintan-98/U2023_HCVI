//

#ifndef DLOGMOD_H
 #include "DlogMod.h"
#endif  
#include <vector>
#include <map>

#include <iostream>
#include <iomanip>
#include <string>

#include <istream>
#include <ostream>
#include <iterator>
#include <sstream>
#include <algorithm>
#include <utility>

#define FW               10   // field width for cout
#define HW               30   // header field width for cout


using std::cout;
using std::endl;
using std::ifstream;
using std::istream_iterator;
using std::istringstream;
using std::string;
using std::vector;



using namespace std;



//int         MAX_TESTS   = 10000;
//int         DLOG_STRING = -2;
//
//
//IntS        runI        = 0;
//IntS        tnumI       = 0;
//
//IntS1D      limTestNum_a        (MAX_TESTS);
//FloatS1D    limLL_a             (MAX_TESTS);
//FloatS1D    limHL_a             (MAX_TESTS);
//StringS1D   limUnits_a          (MAX_TESTS);
//StringS1D   limDlogStr_a        (MAX_TESTS);
//BoolM1D     limOrFailed_msa     (MAX_TESTS);
//
//FloatM1D    masured_msa         (MAX_TESTS);

//******************************************************************************************************
//******************************************************************************************************
//******************************************************************************************************

DlogMod DLOGMOD;  // global DLOGMOD object

    vector<IntS>        tnumV;
    vector<BasicVar>    measuredV;



DlogMod::DlogMod (){

    DSTR    = " ";
    TNUM_FW =  6;
    VAL_FW  = 10;
}
DlogMod::~DlogMod(){

}

//******************************************************************************************************


void        DlogMod::DlogOnStart    (UnsignedS DlogModMode){
//-----------------------------------------------------------------------------------
    m_DlogModMode = DlogModMode;
    tnumV.clear     ();
    measuredV.clear ();
    
//    tnumI   = 0;
//    runI++;

}


void        DlogMod::ValueLS        (const BasicVar & TestValue, const IntS & TestNum, TMResultM & localTMResult) {
//-----------------------------------------------------------------------------------

//cout    << setw(20)<< localTMResult;

    DLOG.AccumulateResults  (localTMResult, DLOG.ValueLS ( TestValue  , TestNum ));

//cout
//    << setw( 6)<< TestNum
//    << setw(10)<< TestValue
//    << setw(20)<< localTMResult
//    <<endl;
     
    
    if (m_DlogModMode>0){
        // save values for dlist at end of run
        tnumV.push_back     (TestNum);
        measuredV.push_back (TestValue); 
    }
    
}




void        DlogMod::Text           (const StringS  & Text) {
//-----------------------------------------------------------------------------------

    DLOG.Text ( Text   );
    
    if (m_DlogModMode>0){
        IntS    TestNum = 0;
        tnumV.push_back     (TestNum);
        measuredV.push_back (Text); 
    }
    
}




void        DlogMod::DlogOnStop     (){
//-----------------------------------------------------------------------------------

    if (m_DlogModMode>0){

        BoolS   printHeadder;
        BoolS   printData;
        BoolS   failsOnly;
        
        switch (m_DlogModMode) {
            case (1)    : printHeadder = true ; printData = true ; failsOnly = false ;  break ;
            case (2)    : printHeadder = true ; printData = false; failsOnly = true  ;  break ;
            case (3)    : printHeadder = false; printData = false; failsOnly = false ;  break ;      
            default     : printHeadder = true ; printData = true ; failsOnly = false ;  break ;
        }
 
        string      extraSpace  (3    ,' ');

 
        if (printHeadder){
            // print header
            //---------------------------------------
            unsigned    dashN = TNUM_FW+VAL_FW*4+36+1*8;
            string      dash        (dashN,'-');
            
            cout<<endl;
            cout<<dash<<endl;
            cout
                <<right <<setw(TNUM_FW)  <<"TNUM"      <<DSTR
                <<right <<setw(VAL_FW)   <<"LLIM"      <<DSTR;

            cout<<extraSpace;  // extra space for looks           
            for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
                IntS  sI = si.GetValue()  ;
                cout<<                  " "                   <<DSTR;  // fail
                cout<<setw(VAL_FW)    <<"SITE" + sI.GetText() <<DSTR;                                         
            }
            cout<<extraSpace;  // extra space for looks           

            cout
                <<right << setw(VAL_FW)   <<"HLIM"          <<DSTR
                <<left  << setw( 6)       <<"UNIT"          <<DSTR
                <<left  << setw(30)       <<"TEST_NAME"
                <<endl;
            cout<< dash<<endl;
        }
        
        //---------------------------------------
        // print data
        //---------------------------------------
        BoolM   runRSLT = false;
        LimitStruct LS_1;
//TIME.WaitForAllDelays (); 
//TIME.Wait(1s);

//        for(UnsignedS tnumI=0; tnumI<tnumV.size(); tnumI++){
        for(UnsignedS tnumI=0; tnumI<tnumV.size(); ++tnumI){
//            cout<<   tnumV [tnumI] <<endl;

            if (tnumV [tnumI]==0){ 
                if (printData){ cout << measuredV[tnumI]<<endl; } // dlog text
                continue;
            }        
             
            LS_1 = (tnumV [tnumI]);
     
            IntS        TNUM    = LS_1.GetTestNumber();
            StringS     DTEXT   = LS_1.GetDlogText();
            StringS     UNIT    = LS_1.GetUnits();
 
            // get scale factor
            FloatS      scale   = 1. ;
            if(UNIT==UTL_VOID)  { 
                UNIT="";  // no need to print UTL_VOID
            }else{
                StringS     uSTR    = UNIT.Substring(0,1);

                if      (uSTR =="G"){  scale = 1./1000000000.;}
                else if (uSTR =="M"){  scale = 1./1000000.; }
                else if (uSTR =="k"){  scale = 1./1000.; }
                else if (uSTR =="K"){  scale = 1./1000.; }
                else if (uSTR =="m"){  scale = 1000.; }
                else if (uSTR =="u"){  scale = 1000000.; }
                else if (uSTR =="n"){  scale = 1000000000.; }
                else if (uSTR =="p"){  scale = 1000000000000.; }
            }
            
            FloatM      measuredMS  =    measuredV[tnumI].GetFloatM()*scale;

            FloatM      LLIM        = LS_1.GetLowLimit ().GetFloatM()*scale;  // who needs FloatM limits ????
            FloatM      HLIM        = LS_1.GetHighLimit().GetFloatM()*scale;


//            TMResultM   RSLT    = LS_1.GetResult();  // not working in "overide fails" !!!!            
            BoolM   RSLT  =false;
//            RSLT    |= (measuredMS<LLIM) || (measuredMS>HLIM); // does not seem to work
//            RSLT    |= (measuredMS<LLIM);
//            RSLT    |= (measuredMS>HLIM);

    
            for (SiteIter si = SelectedSites.Begin(); !si.End(); ++si) {
                if(LLIM!=UTL_VOID)  { 
                    if (measuredMS[*si]<LLIM.GetScalarValue() )   {RSLT [*si] |= 1;}    // fail
                }                
                if(HLIM!=UTL_VOID)  {
                    if (measuredMS[*si]>HLIM.GetScalarValue() )   {RSLT [*si] |= 1;}    // fail
                } 
            }
            runRSLT |= RSLT;



            if ( printData || (failsOnly&&RSLT.AnyEqual(1))    ){
        
                // print tnum
                cout << right <<setw( TNUM_FW)  <<TNUM      <<DSTR;
                    
                // print llim
                if(LLIM!=UTL_VOID)  {cout<<right<<setw(VAL_FW)  <<LLIM.GetScalarValue()    <<DSTR;}
                else                {cout<<right<<setw(VAL_FW)  <<" "                      <<DSTR;}
                
                // print measured           
                cout<<extraSpace;  // extra space for looks           
                for (SiteIter si = SelectedSites.Begin(); !si.End(); ++si) {

                    if (RSLT [*si] )           {cout << "F"<<DSTR;}           // fail
                    else                       {cout << " "<<DSTR;}               

    //                if(LLIM!=UTL_VOID)  { 
    //                    if (measuredMS[*si]<LLIM.GetScalarValue() )   {RSLT [*si] |= 1;cout << "FL"<<DSTR;}    // fail low limit
    //                    else                                          {                cout << "  "<<DSTR;}
    //                }                
    //                if(HLIM!=UTL_VOID)  {
    //                    if (measuredMS[*si]>HLIM.GetScalarValue() )   {RSLT [*si] |= 1;cout << "FH"<<DSTR;}    // fail high limit
    //                    else                                          {                cout << "  "<<DSTR;}
    //                } 

                    cout<<right<<setw(VAL_FW)  <<measuredMS [*si] <<DSTR;    // data    
                   
                }
                cout<<extraSpace;  // extra space for looks           

                // print hlim
                if(HLIM!=UTL_VOID)  {cout<<right<<setw(VAL_FW)  <<HLIM.GetScalarValue()    <<DSTR;}
                else                {cout<<right<<setw(VAL_FW)  <<" "                      <<DSTR;}

                // print units, dlog text
                cout   
                    <<left<<setw( 6)  <<UNIT      <<DSTR
    //                <<left<<setw(4)   <<uSTR      <<DSTR
    //                <<left<<setw(20)  <<scale     <<DSTR
    //                <<left<<setw(2)   <<RSLT        <<DSTR
    //                <<left<<setw(2)   <<runRSLT     <<DSTR
                    <<left<<setw(30)  <<DTEXT
                    <<endl;


            } // print data loop
        } // all tests loop


        // run result
        //---------------------
        if (m_DlogModMode != 3){ cout<<endl;}
        
        cout<<left <<setw(4)            <<"RUN"
            <<right<<setw(VAL_FW)       <<++runNumber  //++
            <<right<<setw(TNUM_FW+7-4)  <<"";


        for (SiteIter si = SelectedSites.Begin(); !si.End(); ++si) {
            IntS  sI = si.GetValue()  ; 
            
            if (runRSLT [*si] ) {cout<<right<<setw(VAL_FW) << "S" + sI.GetText()+ "_FAIL";}         // fail
            else                {cout<<right<<setw(VAL_FW) << "S" + sI.GetText()+ "_PASS";}               
            cout<<DSTR<<"  ";
       
        }       
        cout<<endl;
   
    }

}


//

#include "deskewWaveform.h"

#include <vector>
#include <map>
#include <string>
#include <cmath>


#include <fstream>      // for file io

#include <iostream>
#include <iomanip>
#include <istream>
#include <ostream>
#include <iterator>
#include <sstream>
#include <algorithm>
#include <utility>


#include "Unison.h"
#include "ModDemod.h"


using std::cout;
using std::endl;
using std::ifstream;
using std::istream_iterator;
using std::istringstream;
using std::string;
using std::vector;


#define FW               10   // field width for cout
#define HW               30   // header field width for cout
#define CF_SZ            12   // number of cal factors per freq : 12 = 3*4 generators

using namespace std;

DeskewWave DESKEW_WAVE;  // create global DESKEW_WAVE

    map<IntS,IntS>  freqToIndxMap;    

    vector<FloatS>  deskew10mhzV;
    vector<FloatS>  deskew50mhzV;
    vector<FloatS>  deskew100mhzV;
    

    //---------------------------------------------------------------------------------
    DeskewWave::DeskewWave (){
        m_calFileLoaded = false;
       
    };
    DeskewWave::~DeskewWave(){};
//--------------------------------------------------------------------------------------


std::string     Trim        (const std::string& str,
                             const std::string& whitespace = " \t"){
    int strBegin = str.find_first_not_of(whitespace);
    
    if (strBegin == std::string::npos)
        return ""; // no content

    int strEnd      = str.find_last_not_of(whitespace);
    int strRange    = strEnd - strBegin + 1;

    return str.substr(strBegin, strRange);
}

std::string     Reduce      (const std::string& str,
                             const std::string& fill       = " ",
                             const std::string& whitespace = " \t"){
    // trim first
    std::string result = Trim (str, whitespace);

    // replace "whitespace" sub ranges with "fill"
    int     beginSpace = result.find_first_of(whitespace);
    while (beginSpace != std::string::npos)
    {
        int endSpace = result.find_first_not_of(whitespace, beginSpace);
        int range    = endSpace - beginSpace;

        result.replace(beginSpace, range, fill);

        int newStart = beginSpace + fill.length();
        beginSpace   = result.find_first_of(whitespace, newStart);
    }

    return result;
}
vector<string>  Tokenise    (string const& input){
    istringstream               str(input);
    istream_iterator<string>    cur(str);
    istream_iterator<string>    end;
    
    return   vector<string>     (cur, end);
}

//--------------------------------------------------------------------------------------

UnsignedM       GetChanNum  (PinM Pin, IntM eraseSize){
    // get channel number from pin the hard way!

    SitesContext cxt (LOADED_SITES_TYPE);
    
    StringM     srcChanStr;
    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {srcChanStr[*si] = Pin.GetChannelName(*si);}
    srcChanStr.Erase(0,eraseSize);
    
    UnsignedM   srcChan;
    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {srcChan[*si] = UnsignedS (srcChanStr [*si] );}

    return (srcChan);
}





UnsignedS       PortIsOdd   (const UnsignedS sPort){
    // return 1 if odd, 0 if even
        if (sPort % 2) return(1);
        else           return(0);      
}
//--------------------------------------------------------------------------------------

int     DeskewWave::ReadCalFile             (StringS calFileName){

    ifstream     calFile (calFileName);
    
    if (!calFile) { cout<<"could not open deskew cal file " <<calFileName<<endl; return (1);}

    cout<<"Reading deskew cal file " <<calFileName<<" ...";

    StringS         inLine; 
    string          sLine;
    string          sLineReduced;
    string          tStr;
    vector<string>  strV;

    IntS        rfGen;
    IntS        awgFilter;
    IntS        irfFreq;
    FloatS      skew;
    FloatS      phase;
    FloatS      mag;

    IntS            deskewI= 0;


    while( getline( calFile , sLine)){
    
        sLineReduced = Reduce   (sLine, " " ," \t" );
        strV         = Tokenise (sLineReduced);

//cout<<"sLine:          "<<sLine         <<endl;
//cout<<"sLineReduced:   "<<sLineReduced  <<endl;
//cout<<"strV.size:"<<strV.size()<<": "   <<endl;
//for (int i = 0; i < strV.size() ; i++){cout<<"     "<<strV[i]<<endl;}

        if       ( strV.size()==0)              { // blank line
        
            //cout<<"BLANK"<<endl;
        }else if  (!sLine.find_first_of("#"))   { // # line
        
//            cout<<"####"<<endl ;             
        }else                                   { // data line
 
//cout<<"strV.size:"<<strV.size()<<": "   <<endl;
//for (int i = 0; i < strV.size() ; i++){cout<<"     "<<strV[i]<<endl;}
 
            rfGen       = IntS  ( StringS(  strV[0].c_str() ) );
            awgFilter   = IntS  ( StringS(  strV[1].c_str() ) );
            irfFreq     = IntS  ( StringS(  strV[2].c_str() ) );
            skew        = FloatS( StringS(  strV[3].c_str() ) ) /1ps;
            phase       = FloatS( StringS(  strV[4].c_str() ) );
            mag         = FloatS( StringS(  strV[5].c_str() ) );
            mag         = MATH.Log(mag) *10; //db
            
            if      (rfGen == 1){
                if      (awgFilter == 10){
                
                
                    freqToIndxMap[irfFreq] = deskewI;
                    deskewI += CF_SZ;

                    deskew10mhzV.push_back(skew);
                    deskew10mhzV.push_back(phase);
                    deskew10mhzV.push_back(mag);
                    deskew10mhzV.push_back( __builtin_nan("") );
                    deskew10mhzV.push_back( __builtin_nan("") );
                    deskew10mhzV.push_back( __builtin_nan("") );
                    deskew10mhzV.push_back( __builtin_nan("") );
                    deskew10mhzV.push_back( __builtin_nan("") );
                    deskew10mhzV.push_back( __builtin_nan("") );
                    deskew10mhzV.push_back( __builtin_nan("") );
                    deskew10mhzV.push_back( __builtin_nan("") );
                    deskew10mhzV.push_back( __builtin_nan("") );
                    
                }else if (awgFilter == 50){
                
                    deskew50mhzV.push_back(skew);
                    deskew50mhzV.push_back(phase);
                    deskew50mhzV.push_back(mag);
                    deskew50mhzV.push_back( __builtin_nan("") );
                    deskew50mhzV.push_back( __builtin_nan("") );
                    deskew50mhzV.push_back( __builtin_nan("") );
                    deskew50mhzV.push_back( __builtin_nan("") );
                    deskew50mhzV.push_back( __builtin_nan("") );
                    deskew50mhzV.push_back( __builtin_nan("") );
                    deskew50mhzV.push_back( __builtin_nan("") );
                    deskew50mhzV.push_back( __builtin_nan("") );
                    deskew50mhzV.push_back( __builtin_nan("") );
                   
                }else if (awgFilter == 100){

                    deskew100mhzV.push_back(skew);
                    deskew100mhzV.push_back(phase);
                    deskew100mhzV.push_back(mag);
                    deskew100mhzV.push_back( __builtin_nan("") );
                    deskew100mhzV.push_back( __builtin_nan("") );
                    deskew100mhzV.push_back( __builtin_nan("") );
                    deskew100mhzV.push_back( __builtin_nan("") );
                    deskew100mhzV.push_back( __builtin_nan("") );
                    deskew100mhzV.push_back( __builtin_nan("") );
                    deskew100mhzV.push_back( __builtin_nan("") );
                    deskew100mhzV.push_back( __builtin_nan("") );
                    deskew100mhzV.push_back( __builtin_nan("") );
                           
                }else{
                    cout<<"!!!!!! G1 awgFilter not implemented"<<endl;
                }
                
                
            }else if (rfGen <= 4 ){    
                IntS   i = freqToIndxMap[irfFreq] + (rfGen-1)* 3;
               
                if      (awgFilter == 10){
                    deskew10mhzV[i  ] = (skew);
                    deskew10mhzV[i+1] = (phase);
                    deskew10mhzV[i+2] = (mag);

                }else if (awgFilter == 50){  
                   
                    deskew50mhzV[i  ] = (skew);
                    deskew50mhzV[i+1] = (phase);
                    deskew50mhzV[i+2] = (mag);
                    
                }else if (awgFilter == 100){  
                   
                    deskew100mhzV[i  ] = (skew);
                    deskew100mhzV[i+1] = (phase);
                    deskew100mhzV[i+2] = (mag);
                }else{
                    cout<<"!!!!!! G"<< rfGen <<" awgFilter not implemented"<<endl;
                }   
            }else{
                cout<<"!!!!!! G"<< rfGen <<" not implemented"<<endl;
            }   
    
        }// data line

//cout<<endl;

    }// sLine

    cout<<"    done loading deskew cal";    
    m_calFileLoaded = true;
 
    // get calibration step
    std::map<IntS,IntS>::iterator   ii      = freqToIndxMap.begin() ;
    IntS    freq1   = (*ii).first   ;
    ++ii;
    IntS    freq2   = (*ii).first   ;
    IntS    calFreqStep   = MATH.Abs(freq2 - freq1);

    // HOW TO DO THIS??    
//    StringS t       = CONV.IntToString(calFreqStep);
//    m_calFreqStep   = FloatS(t);
    m_calFreqStep   = (float)(calFreqStep);



    if (m_calFreqStep<=0) {
        cout<<"calFreqStep: " <<m_calFreqStep<< " NOT GOOD "<< endl;
        m_calFreqStep = 1.; 
        return (1);
    }
    
    return (0);
}

int     DeskewWave::PrintCalData            (){


    IntS        rfGen;
    IntS        awgFilter;
    IntS        irfFreq;


cout<< endl;
cout<<"# deskew10mhzV.size: " << deskew10mhzV.size()  <<": " << deskew10mhzV.size() /CF_SZ <<endl;
cout<<"# calFreqStep:       " << m_calFreqStep   <<endl;


cout<< fixed << setprecision(3) << right<<setw(FW);

// print header
    cout
        <<setw(FW)<<"#   rfFreq"
        <<setw(FW)<<"awgFilter";

    for (int genI = 1; genI<=4; ++genI){ 
        cout
            <<setw(FW*2-1)<<"skewGen" <<genI
            <<setw(FW-1)<<"phaseGen"<<genI
            <<setw(FW-1)<<"magGen"  <<genI;
    }
    cout<< endl;
      
        
        

for ( std::map<IntS,IntS>::iterator ii = freqToIndxMap.begin(); ii != freqToIndxMap.end(); ++ii){
    int i = (*ii).second;
    
    cout
        <<setw(FW)<<(*ii).first    
        <<setw(FW)<<"10"            //awgFilter
        <<setw(FW*2)<<deskew10mhzV[i  ]
        <<setw(FW)<<deskew10mhzV[i+1]
        <<setw(FW)<<deskew10mhzV[i+2]
        <<setw(FW*2)<<deskew10mhzV[i+3]
        <<setw(FW)<<deskew10mhzV[i+4]
        <<setw(FW)<<deskew10mhzV[i+5]
        <<setw(FW*2)<<deskew10mhzV[i+6]
        <<setw(FW)<<deskew10mhzV[i+7]
        <<setw(FW)<<deskew10mhzV[i+8]
        <<setw(FW*2)<<deskew10mhzV[i+9]
        <<setw(FW)<<deskew10mhzV[i+10]
        <<setw(FW)<<deskew10mhzV[i+11]<<endl;
}
cout<<endl;

for ( std::map<IntS,IntS>::iterator ii = freqToIndxMap.begin(); ii != freqToIndxMap.end(); ++ii){
    int i = (*ii).second;
    
    cout
        <<setw(FW)<<(*ii).first    
        <<setw(FW)<<"50"            //awgFilter
        <<setw(FW*2)<<deskew50mhzV[i  ]
        <<setw(FW)<<deskew50mhzV[i+1]
        <<setw(FW)<<deskew50mhzV[i+2]
        <<setw(FW*2)<<deskew50mhzV[i+3]
        <<setw(FW)<<deskew50mhzV[i+4]
        <<setw(FW)<<deskew50mhzV[i+5]
        <<setw(FW*2)<<deskew50mhzV[i+6]
        <<setw(FW)<<deskew50mhzV[i+7]
        <<setw(FW)<<deskew50mhzV[i+8]
        <<setw(FW*2)<<deskew50mhzV[i+9]
        <<setw(FW)<<deskew50mhzV[i+10]
        <<setw(FW)<<deskew50mhzV[i+11]<<endl;
}
cout<<endl;

for ( std::map<IntS,IntS>::iterator ii = freqToIndxMap.begin(); ii != freqToIndxMap.end(); ++ii){
    int i = (*ii).second;
    
    cout
        <<setw(FW)<<(*ii).first    
        <<setw(FW)<<"100"            //awgFilter
        <<setw(FW*2)<<deskew100mhzV[i  ]
        <<setw(FW)<<deskew100mhzV[i+1]
        <<setw(FW)<<deskew100mhzV[i+2]
        <<setw(FW*2)<<deskew100mhzV[i+3]
        <<setw(FW)<<deskew100mhzV[i+4]
        <<setw(FW)<<deskew100mhzV[i+5]
        <<setw(FW*2)<<deskew100mhzV[i+6]
        <<setw(FW)<<deskew100mhzV[i+7]
        <<setw(FW)<<deskew100mhzV[i+8]
        <<setw(FW*2)<<deskew100mhzV[i+9]
        <<setw(FW)<<deskew100mhzV[i+10]
        <<setw(FW)<<deskew100mhzV[i+11]<<endl;
}




    return (0);



}

//--------------------------------------------------------------------------------------

int     DeskewWave::SelectDeskewCalfactor   (PinM SRC, BoolS useSplitMode, FloatS rfFreq,     FloatS waveformFS, FloatS awgFilterFreq){

    if (!m_calFileLoaded){
        StringS     calFile = "/opt/ltx_nic/calfiles/deskewCalFile_" + SYS.GetTesterName() + ".cal";
        ReadCalFile     (calFile);
    }

    m_FS            = waveformFS;
    m_useSplitMode  = useSplitMode;
    // find cal index
    UnsignedS   irfFreq;
    FloatS      ratio = rfFreq/1MHz / (m_calFreqStep) ;
    
    irfFreq = (unsigned) MATH.Round( ratio );      
    irfFreq = irfFreq * (unsigned)m_calFreqStep;
    
    
    int calArrayIndex = freqToIndxMap[irfFreq];
    
//     cout
//        <<setw(FW)<<rfFreq /1MHz 
//        <<setw(FW)<<ratio 
//        <<setw(FW)<<irfFreq  
//        <<setw(FW)<<calArrayIndex;
////        <<endl;

 
    // set cal factor array
    FloatS1D    deskewCalfactorA (CF_SZ);

    if       (awgFilterFreq<=10MHz){
        for(int i = 0; i<CF_SZ; ++i){
            deskewCalfactorA  [i] = deskew10mhzV  [ calArrayIndex + i ];
        }
    }else if (awgFilterFreq<=50MHz){ 
        for(int i = 0; i<CF_SZ; ++i){
            deskewCalfactorA  [i] = deskew50mhzV  [ calArrayIndex + i ];
        }    
    }else                          {
        for(int i = 0; i<CF_SZ; ++i){
            deskewCalfactorA  [i] = deskew100mhzV [ calArrayIndex + i ];
        }    
    }

//    cout<<" ===> ";
//    for(int i = 0; i<CF_SZ; ++i){
//        cout<<setw(FW)<<deskewCalfactorA  [i];
//    }
//    cout<<endl;


    // set deskew per site
    SitesContext cxt (LOADED_SITES_TYPE);
    
    UnsignedS   srcGenI      ;
    UnsignedM   srcGen      ;
    UnsignedM   srcChan     = GetChanNum (SRC ,5);
    BoolS       firstOdd    = true;
    BoolS       firstEven   = true;
        
    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
        if (m_useSplitMode)   {firstOdd = true; firstEven = true; } // RF_GEN_SPLIT mode only uses gen 1 or 2
        if (PortIsOdd (srcChan[*si]) ){
            if  (firstOdd)  {srcGen [*si] = 1;firstOdd  = false;} 
            else            {srcGen [*si] = 3;                  }   // RF_GEN_PER_PORT mode   
        }else{
            if  (firstEven) {srcGen [*si] = 2;firstEven = false;}               
            else            {srcGen [*si] = 4;                  }   // RF_GEN_PER_PORT mode                  
        }

        srcGenI = srcGen [*si];
        m_timeSkewPs   [*si] = deskewCalfactorA [(srcGenI-1)*3 +0];
        m_phaseSkewDeg [*si] = deskewCalfactorA [(srcGenI-1)*3 +1];
        m_ampDb        [*si] = deskewCalfactorA [(srcGenI-1)*3 +2];
    }      


    return (0);

}



int     DeskewWave::GetDeskewCalfactor      (FloatS &waveformFS, FloatM &timeSkewPs ,FloatM &phaseSkewDeg, FloatM &ampDb ){
//-----------------------------------------------------------------------------------------------------------------
//    SitesContext cxt (LOADED_SITES_TYPE);

    waveformFS    = m_FS;
    timeSkewPs    = m_timeSkewPs;
    phaseSkewDeg  = m_phaseSkewDeg;
    ampDb         = m_ampDb;
    return (0);

}





//--------------------------------------------------------------------------------------

int     DeskewWave::SetDeskewCalfactors     (PinM SRC, FloatS1D    &deskewCalfactorA ){

  
    // set cal factor array
//    FloatS1D    deskewCalfactorA (CF_SZ);

 
//    cout<<" ===> ";
//    for(int i = 0; i<CF_SZ; ++i){
//        cout<<setw(FW)<<deskewCalfactorA  [i];
//    }
//    cout<<endl;


    // set deskew per site
    SitesContext cxt (LOADED_SITES_TYPE);
    
    UnsignedS   srcGenI      ;
    UnsignedM   srcGen      ;
    UnsignedM   srcChan     = GetChanNum (SRC,5);
    BoolS       firstOdd    = true;
    BoolS       firstEven   = true;
        
    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
        if (m_useSplitMode)   {firstOdd = true; firstEven = true; } // RF_GEN_SPLIT mode only uses gen 1 or 2
        if (PortIsOdd (srcChan[*si]) ){
            if  (firstOdd)  {srcGen [*si] = 1;firstOdd  = false;} 
            else            {srcGen [*si] = 3;                  }   // RF_GEN_PER_PORT mode   
        }else{
            if  (firstEven) {srcGen [*si] = 2;firstEven = false;}               
            else            {srcGen [*si] = 4;                  }   // RF_GEN_PER_PORT mode                  
        }

        srcGenI = srcGen [*si];
        m_timeSkewPs   [*si] = deskewCalfactorA [(srcGenI-1)*3 +0];
        m_phaseSkewDeg [*si] = deskewCalfactorA [(srcGenI-1)*3 +1];
        m_ampDb        [*si] = deskewCalfactorA [(srcGenI-1)*3 +2];
    }      


    return (0);

}




int     DeskewWave::SetDeskewCalfactor      (FloatS  waveformFS, FloatM  timeSkewPs ,FloatM  phaseSkewDeg, FloatM  ampDb ){
//-----------------------------------------------------------------------------------------------------------------
    SitesContext cxt (LOADED_SITES_TYPE);

    m_FS            = waveformFS;
    m_timeSkewPs    = timeSkewPs;
    m_phaseSkewDeg  = phaseSkewDeg;
    m_ampDb         = ampDb;
    return (0);

}
//--------------------------------------------------------------------------------------


void    DeskewWave::ApplyDeskew             (PinM SRC, FloatS1D &IaryRef, FloatS1D &QaryRef, FloatM1D   &IaryMS, FloatM1D   &QaryMS, BoolS  DebugPrint){
//-----------------------------------------------------------------------------------------------------------------
       
    FloatS1D    Iary           ;
    FloatS1D    Qary           ;

    SitesContext cxt (LOADED_SITES_TYPE);
    
    UnsignedM   srcGen      ;
    UnsignedM   srcChan     = GetChanNum (SRC,5);
    BoolS       firstOdd    = true;
    BoolS       firstEven   = true;
        
    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {

        if (DebugPrint ){  
            if (m_useSplitMode)   {firstOdd = true; firstEven = true; }   // RF_GEN_SPLIT mode only uses gen 1 or 2
            if (PortIsOdd (srcChan[*si]) ){
                if  (firstOdd)  {srcGen [*si] = 1;firstOdd  = false;} 
                else            {srcGen [*si] = 3;                  }   // RF_GEN_PER_PORT mode   
            }else{
                if  (firstEven) {srcGen [*si] = 2;firstEven = false;}               
                else            {srcGen [*si] = 4;                  }   // RF_GEN_PER_PORT mode                  
            }                   
        }
        // copy ref arrays            
        Iary        = IaryRef;
        Qary        = QaryRef;
        // deskew
        MD_MATH.SkewIQ                     (Iary, Qary, m_FS,    m_timeSkewPs   [*si] *1ps    );     
        MD_MATH.QuadraturePhaseCorrection  (Iary, Qary,          m_phaseSkewDeg [*si]         );
        Qary *= MATH.Pow                   (FloatS(10.0),FloatS( m_ampDb        [*si] /20.0)  );
        MD_MATH.NormalizeToRss             (Iary, Qary);  
        // place in MS array           
        IaryMS[*si] = Iary;
        QaryMS[*si] = Qary;
    }      


    if (DebugPrint ){  
        cout<<"\nDEBUG "<< __func__<<endl;
        cout<<"pin            ";for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {cout<<right<<setw(FW) << SRC.GetChannelName(*si);}cout << endl;
        cout<<"generator      ";for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {cout<<right<<setw(FW) << srcGen            [*si];}cout << endl;
        cout<<"timeSkewPs     ";for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {cout<<right<<setw(FW) << m_timeSkewPs      [*si];}cout << endl;
        cout<<"phaseSkewDeg   ";for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {cout<<right<<setw(FW) << m_phaseSkewDeg    [*si];}cout << endl;
        cout<<"ampSkewDb      ";for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {cout<<right<<setw(FW) << m_ampDb           [*si];}cout << endl;
    }

}


void    DeskewWave::ApplyDeskew             (PinM SRC, BoolS useSplitMode, FloatS rfFreq,     FloatS waveformFS, FloatS awgFilterFreq, FloatS1D &IaryRef, FloatS1D &QaryRef, FloatM1D   &IaryMS, FloatM1D   &QaryMS, BoolS  DebugPrint){
//-----------------------------------------------------------------------------------------------------------------

    SelectDeskewCalfactor   (SRC, useSplitMode, rfFreq, waveformFS, awgFilterFreq);
    ApplyDeskew             (SRC, IaryRef, QaryRef, IaryMS, QaryMS, DebugPrint);
       
}




int     DeskewWave::ReadCsvFile             (StringS calFileName){
    ifstream     calFile (calFileName);
    
    if (!calFile) { cout<<"could not open csv file " <<calFileName<<endl; return (1);}

    cout<<"Reading csv file " <<calFileName<<" ...";

    StringS         inLine; 
    string          sLine;
    string          sLineReduced;
    string          tStr;
    vector<string>  strV;

    IntS        rfGen;
    IntS        awgFilter;
    IntS        irfFreq;
    FloatS      skew;
    FloatS      phase;
    FloatS      mag;

    IntS            deskewI= 0;


    while( getline( calFile , sLine)){
    
        sLineReduced = Reduce   (sLine, " " ," \t" );
        strV         = Tokenise (sLineReduced);

//cout<<"sLine:          "<<sLine         <<endl;
//cout<<"sLineReduced:   "<<sLineReduced  <<endl;
//cout<<"strV.size:"<<strV.size()<<": "   <<endl;
//for (int i = 0; i < strV.size() ; i++){cout<<"     "<<strV[i]<<endl;}

        if       ( strV.size()==0)              { // blank line
        
            //cout<<"BLANK"<<endl;
        }else if  (!sLine.find_first_of("#"))   { // # line
        
//            cout<<"####"<<endl ;             
        }else                                   { // data line
 
cout<<"strV.size:"<<strV.size()<<": "   <<endl;
for (int i = 0; i < strV.size() ; i++){cout<<"     "<<strV[i]<<endl;}

        }
    }
    return (0);

}

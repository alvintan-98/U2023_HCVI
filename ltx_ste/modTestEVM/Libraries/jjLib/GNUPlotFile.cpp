#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>

#include "GNUPlotFile.h"

#include <fstream>      // for file io

#include <vector>
#include <algorithm>


using namespace std;

GNUPlotFile GPFILE;  // global GNUPlotFile object

/////////////////////////////////////////////////////////////////

GNUPlotFile::GNUPlotFile     ( ) {
     
    SetDebugLevel(0);  // 1 = debug on

    m_dataFilePath  = SYS.GetProgramPath() ;
    m_dateCode      = "_1201xx";
    
    m_printStrBuff  = false;
    m_saveStrBuff   = false;
    
}
GNUPlotFile::~GNUPlotFile                () {
    if (DebugLevel){
        cout << "running destructor  ~GNUPlotFile  "  << endl;  
    }

}
//------------------------------------------------
IntS    GNUPlotFile::SetDebugLevel           (IntS    Level){
    DebugLevel = Level;
    return 0;
}

IntS    GNUPlotFile::SetDataFileName         (StringS dataFileName){
    if (dataFileName.Length() > 0 ){
        m_dataFileName = dataFileName;
    }else{
        cout << "!!! Bad dataFileName "; // /"" << dataFileName<< "/" from GNUPlotFile::SetDataFileName " << endl;
    }
    return 0;
}
StringS GNUPlotFile::GetDataFileName         (){
    return m_dataFileName;
}
//------------------------------------------------
IntS    GNUPlotFile::SetDataFilePath         (StringS dataFilePath){
    if (dataFilePath.Length() > 0 ){
        m_dataFilePath = dataFilePath;
    }else{
        cout << "!!! Bad dataFilePath ";  // /"" << dataFilePath<< "/" from GNUPlotFile::SetDataFilePath " << endl;
    }
    return 0;
}
StringS GNUPlotFile::GetDataFilePath         (){
    return m_dataFilePath;
}


//////////////////////////////////////////////////////////////////////////
// stream data
void    GNUPlotFile::SaveStreamHeader       (StringS dataFileName, std::stringstream  &strBuff ,                            bool   appendToFile){
    //   save stringstream to file
    m_dataFileName      = dataFileName + m_dateCode ;

    // create header
    //----------------------------------------------------------
    unsigned     HW  = 30;
    strBuff<<left<<setw(HW)<<"# Tester_Name"  << SYS.GetTesterName() <<endl;
    strBuff<<left<<setw(HW)<<"# Tester_OS"    << SYS.GetTesterOS()   <<endl;

    UnsignedS        month,  day ,   year;
    TIME.GetDate    (month,  day ,   year) ;
    strBuff<<left<<setw(HW)<<"# Date"         <<setw(3)<<day  <<setw(3)<<month    <<setw(5)<<year <<endl;

    UnsignedS    hour,  minute ,   second;
    TIME.GetTime    (hour,  minute ,   second);
    strBuff<<left<<setw(HW)<<"# Time"         <<setw(3)<<hour <<setw(3)<<minute  <<setw(3)<<second <<endl;


    if (m_printStrBuff){ cout << strBuff.str();  }      // print buffer to cout

    if (m_saveStrBuff){                                 // check global save flag
 
        StringS fullPath = m_dataFilePath + m_dataFileName;

        if (DebugLevel){cout << "saving file header " << fullPath  << " ... ";};

        // open file 
        ofstream    plotDataFile;
        if(appendToFile)    { plotDataFile.open (fullPath , ios::app ); }   // append to file  cout << "append to file" <<endl;
        else                { plotDataFile.open (fullPath );            }   // start new file  cout << "start new file" <<endl;
        
        if(plotDataFile){ 
            plotDataFile << strBuff.str();          // print buffer to file              
            plotDataFile.close();

            if (DebugLevel){cout << " DONE " <<endl; }
        }else{
            cout << " !!! could not open file for write !!!" << endl;  
        } //plotDataFile
    }
    
    strBuff.str("");                                // clear buffer
   
}






void    GNUPlotFile::SaveStream             (StringS dataFileName, std::stringstream  &strBuff ,                            bool   appendToFile){
    //   save stringstream to file
    m_dataFileName      = dataFileName + m_dateCode ;


    if (m_printStrBuff){ cout << strBuff.str();  }      // print buffer to cout

    if (m_saveStrBuff){                                 // check gloal save flag
 
        StringS fullPath = m_dataFilePath + m_dataFileName;

        if (DebugLevel){cout << "saving file        " << fullPath  << " ... ";};

        // open file 
        ofstream    plotDataFile;
        if(appendToFile)    { plotDataFile.open (fullPath , ios::app ); }  // append to file
        else                { plotDataFile.open (fullPath );            }  // start new file
        
        if(plotDataFile){ 
            plotDataFile << strBuff.str();          // print buffer to file              
            plotDataFile.close();

            if (DebugLevel){cout << " DONE " <<endl; }
        }else{
            cout << " !!! could not open file for write !!!" << endl;  
        } //plotDataFile
    }
    
    strBuff.str("");                                // clear buffer
   
}
void    GNUPlotFile::SaveData               (StringS dataFileName,          FloatM1D  xMSa     , UnsignedS nLineSeparators, bool   appendToFile){
    // save M1D data array   
    m_dataFileName      = dataFileName;
    m_nLineSeparators   = nLineSeparators;

    StringS fullPath = m_dataFilePath + m_dataFileName;

    if (DebugLevel){cout << "saving file        " << fullPath  << " ... ";};

    // open file 
    ofstream    plotDataFile;
    if(appendToFile)    { plotDataFile.open (fullPath , ios::app ); }  // append to file
    else                { plotDataFile.open (fullPath );            }  // start new file
    
    if(plotDataFile){
    
        UnsignedS   aSize       = xMSa.GetSize();
        unsigned    FW          = 10;               // field width for cout
        BoolS       printHdr    = true;

        plotDataFile << fixed << setprecision(3) << right;  //set fixed floating mode, precision and right justify  

        for (UnsignedS lineI = 0; lineI<aSize; ++lineI){
//            if(printHdr){
//                plotDataFile    <<setw(FW)<< "# lineNum"    <<setw(FW)<< "xData"            << endl;
//                printHdr = false;   
//            }
//                plotDataFile    <<setw(FW)<< lineI          <<setw(FW)<< xMSa   [lineI]     << endl;

            plotDataFile    <<setw(FW)<< xMSa   [lineI]     << endl;

        }
        
        for (UnsignedS lineI = 0; lineI<m_nLineSeparators; ++lineI){       
            plotDataFile << endl; // add separator
        }
       
        plotDataFile.close();

        if (DebugLevel){cout << " DONE " <<endl; }
    }else{
        cout << " !!! could not open file for write !!!" << endl;  
    } //plotDataFile
    
}


//-----------------------------------
// using block
//-----------------------------------
void    GNUPlotFile::StartDataBlock         (StringS dataFileName, BoolS staggerData){

    m_getHdr        = true; 
    m_commentLine   = true;
    m_nColumns      = 0;
    //clear stream buffers
    m_ssLabelBuff.str   (""); 
    m_ssSiteBuff.str    (""); 
    m_ssColIndxBuff.str (""); 
    m_ssDataBuff.str    (""); 

    m_ssLabelBuff   << fixed << setprecision(0) << right;   // set fixed floating mode, precision and right justify
    m_ssSiteBuff    << fixed << setprecision(0) << right;   // set fixed floating mode, precision and right justify
    m_ssColIndxBuff << fixed << setprecision(0) << right;   // set fixed floating mode, precision and right justify
    m_ssDataBuff    << fixed << setprecision(3) << right;   // set fixed floating mode, precision and right justify

    // add one blank line for overlay data, 2 for stagger
                      m_ssColIndxBuff<< endl;  // first  blank line
    if (staggerData) {m_ssColIndxBuff<< endl;} // second blank line

    // create vector that contains list of active sites
    m_activeSiteVector.clear();
    for (SiteIter si = ActiveSites.Begin() ; !si.End(); ++si){
        IntS    siteNum = IntS(si.GetValue());
        m_activeSiteVector.push_back  (siteNum); 
    }

    // create vector that contains list of loaded sites
    m_loadedSiteVector.clear();
    for (SiteIter si = LoadedSites.Begin() ; !si.End(); ++si){
        IntS    siteNum = IntS(si.GetValue());
        m_loadedSiteVector.push_back  (siteNum); 
    }


}
//-----------------------------------
void    GNUPlotFile::AddCol           (StringS dataFileName, StringS dataLabel , UnsignedS    dataValue, UnsignedS fieldWidth){

    m_ssDataBuff << right <<setw(fieldWidth) << dataValue   ; // print value

    if (m_getHdr){      
        if (m_commentLine){
            m_ssColIndxBuff << left << "#";   // column number
            m_ssSiteBuff    << left << "#";   // site label 
            m_ssLabelBuff   << left << "#";   // data label 
        
            fieldWidth      = fieldWidth-1;
            m_commentLine   = false;
        }
            ++m_nColumns ;
            
            m_ssColIndxBuff << right <<setw(fieldWidth) << m_nColumns;      // column number
            m_ssSiteBuff    << right <<setw(fieldWidth) << "all";              // site label 
            m_ssLabelBuff   << right <<setw(fieldWidth) << dataLabel;       // data label 
    }
    

 }
void    GNUPlotFile::AddCol           (StringS dataFileName, StringS dataLabel , FloatS       dataValue, UnsignedS fieldWidth){

    m_ssDataBuff << right <<setw(fieldWidth) << dataValue   ; // print value

    if (m_getHdr){   
        if (m_commentLine){
            m_ssColIndxBuff << left << "#";   // column number
            m_ssSiteBuff    << left << "#";   // site label 
            m_ssLabelBuff   << left << "#";   // data label 
        
            fieldWidth      = fieldWidth-1;
            m_commentLine   = false;
        }
            ++m_nColumns ;
       
            m_ssColIndxBuff << right <<setw(fieldWidth) << m_nColumns;      // column number
            m_ssSiteBuff    << right <<setw(fieldWidth) << "all";              // site label 
            m_ssLabelBuff   << right <<setw(fieldWidth) << dataLabel;       // data label 
    }  
 }
void    GNUPlotFile::AddCol           (StringS dataFileName, StringS dataLabel , double       dataValue, UnsignedS fieldWidth){

    m_ssDataBuff << right <<setw(fieldWidth) << dataValue   ; // print value

    if (m_getHdr){   
        if (m_commentLine){
            m_ssColIndxBuff << left << "#";   // column number
            m_ssSiteBuff    << left << "#";   // site label 
            m_ssLabelBuff   << left << "#";   // data label 
        
            fieldWidth      = fieldWidth-1;
            m_commentLine   = false;
        }
            ++m_nColumns ;
       
            m_ssColIndxBuff << right <<setw(fieldWidth) << m_nColumns;      // column number
            m_ssSiteBuff    << right <<setw(fieldWidth) << "all";           // site label 
            m_ssLabelBuff   << right <<setw(fieldWidth) << dataLabel;       // data label 
    }
    

 }

void    GNUPlotFile::AddCol           (StringS dataFileName, StringS dataLabel , FloatM       dataValue, UnsignedS fieldWidth){

        for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {

            if( std::count  (m_activeSiteVector.begin(), m_activeSiteVector.end(), si.GetValue()) ) {
                m_ssDataBuff << right <<setw(fieldWidth) << dataValue[*si]; // print value if active site
            }
            else{
                m_ssDataBuff << right <<setw(fieldWidth) << "nan";     // print nan otherwise     
            }
        }


    if (m_getHdr){
        UnsignedS fieldWidthL;
        for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si){
            fieldWidthL = fieldWidth;
            // first comment value
            if (m_commentLine){
                m_ssColIndxBuff << left << "#";   // column number
                m_ssSiteBuff    << left << "#";   // site label 
                m_ssLabelBuff   << left << "#";   // data label 
            
                fieldWidthL      = fieldWidth-1;
                m_commentLine   = false;
            }
            ++m_nColumns ;
            IntS    sI      = si.GetValue()  ; 
            StringS siStr   = "S" + sI.GetText(); 
       
            m_ssColIndxBuff << right <<setw(fieldWidthL) << m_nColumns;      // column number
            m_ssSiteBuff    << right <<setw(fieldWidthL) << siStr;           // site label 
            m_ssLabelBuff   << right <<setw(fieldWidthL) << dataLabel;       // data label           
        }
    }
    
}
void    GNUPlotFile::AddCol           (StringS dataFileName, StringS dataLabel , UnsignedM    dataValue, UnsignedS fieldWidth){

        for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si){

            if( std::count  (m_activeSiteVector.begin(), m_activeSiteVector.end(), si.GetValue()) ) {
                m_ssDataBuff << right <<setw(fieldWidth) << dataValue[*si]; // print value if active site
            }
            else{
                m_ssDataBuff << right <<setw(fieldWidth) << "nan";     // print nan otherwise     
            }
        }


    if (m_getHdr){
        UnsignedS fieldWidthL;
        for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si){
            fieldWidthL = fieldWidth;
            // first comment value
            if (m_commentLine){
                m_ssColIndxBuff << left << "#";   // column number
                m_ssSiteBuff    << left << "#";   // site label 
                m_ssLabelBuff   << left << "#";   // data label 
            
                fieldWidthL      = fieldWidth-1;
                m_commentLine   = false;
            }
            ++m_nColumns ;
            IntS    sI      = si.GetValue()  ; 
            StringS siStr   = "S" + sI.GetText(); 
       
            m_ssColIndxBuff << right <<setw(fieldWidthL) << m_nColumns;      // column number
            m_ssSiteBuff    << right <<setw(fieldWidthL) << siStr;           // site label 
            m_ssLabelBuff   << right <<setw(fieldWidthL) << dataLabel;       // data label           
        }
    }
}


//-----------------------------------
void    GNUPlotFile::EndRow           (StringS dataFileName){
   if (m_getHdr){
            m_ssColIndxBuff << endl;       // column number
            m_ssSiteBuff    << endl;       // site label 
            m_ssLabelBuff   << endl;       // data label           
    }
    m_ssDataBuff << endl;                  // print value

    m_getHdr = false; 
}
void    GNUPlotFile::SaveDataBlock          (StringS dataFileName, bool   appendToFile){
    //   save stringstream to file
    m_dataFileName      = dataFileName + m_dateCode ;

    // print block table to cout
    if (m_printStrBuff){
        cout << m_ssColIndxBuff.str();  
        cout << m_ssSiteBuff.str();  
        cout << m_ssLabelBuff.str();  
        cout << m_ssDataBuff.str();  
    } 
    
    if (m_saveStrBuff){                                 // check gloal save flag
 
        StringS fullPath = m_dataFilePath + m_dataFileName;

        if (DebugLevel){cout << "saving file        " << fullPath  << " ... ";};

        // open file 
        ofstream    plotDataFile;
        if(appendToFile)    { plotDataFile.open (fullPath , ios::app ); }  // append to file
        else                { plotDataFile.open (fullPath );            }  // start new file
        
        if(plotDataFile){ 
            // print block table to file
            plotDataFile << m_ssColIndxBuff.str();  
            plotDataFile << m_ssSiteBuff.str();  
            plotDataFile << m_ssLabelBuff.str();  
            plotDataFile << m_ssDataBuff.str();  

            plotDataFile.close();

            if (DebugLevel){cout << " DONE " <<endl; }
        }else{
            cout << " !!! could not open file for write !!!" << endl;  
        } //plotDataFile
    }
    
    m_nColumns      = 0;
    //clear stream buffers
    m_ssLabelBuff.str   (""); 
    m_ssSiteBuff.str    (""); 
    m_ssColIndxBuff.str (""); 
    m_ssDataBuff.str    (""); 
   
}


//////////////////////////////////////////////////////////////////////////

#ifndef GNU_PLOT_FILE_H
#define GNU_PLOT_FILE_H


#include <Unison.h>

//#include <fstream>      // for file io
#include <sstream>      // stream class for strings
//#include <string>
//#include <iostream>
//#include <iomanip>

using namespace std;

class GNUPlotFile
{
public:

    StringS         m_dateCode;
    
    bool            m_printStrBuff;     
    bool            m_saveStrBuff;     


    GNUPlotFile    ();
    ~GNUPlotFile   ();
    
    IntS    SetDebugLevel       (IntS   Level = 0);  // 0=>> no debug, 1=>> some debug

    
    void    SaveStreamHeader    (StringS    fileName, std::stringstream  &strBuff,                               bool   appendToFile=1);
    void    SaveStream          (StringS    fileName, std::stringstream  &strBuff,                               bool   appendToFile=1);
    void    SaveData            (StringS    fileName,          FloatM1D  xMSa    , UnsignedS nLineSeparators=1 , bool   appendToFile=1);

    IntS    SetDataFileName     (StringS    dataFileName);
    StringS GetDataFileName     ();
    
    IntS    SetDataFilePath     (StringS    dataFilePath);
    StringS GetDataFilePath     ();


    void    StartDataBlock      (StringS    fileName, BoolS staggerData);
    void    AddCol              (StringS    fileName, StringS dataLabel , UnsignedS dataValue, UnsignedS fieldWidth=10);
    void    AddCol              (StringS    fileName, StringS dataLabel , FloatS    dataValue, UnsignedS fieldWidth=10);
    void    AddCol              (StringS    fileName, StringS dataLabel , double    dataValue, UnsignedS fieldWidth=10);

    void    AddCol              (StringS    fileName, StringS dataLabel , FloatM    dataValue, UnsignedS fieldWidth=10);
    void    AddCol              (StringS    fileName, StringS dataLabel , UnsignedM dataValue, UnsignedS fieldWidth=10);
    void    EndRow              (StringS    fileName);
    void    SaveDataBlock       (StringS    fileName, bool   appendToFile);

//////////////////////////////////////////////////////////////////////////////////////////

private:

    IntS            DebugLevel;
    
    StringS         m_dataFilePath;
    StringS         m_dataFileName;

    UnsignedS       m_nAppends;
    UnsignedS       m_nLineSeparators;
    
    BoolS           m_getHdr;
    BoolS           m_commentLine;
    UnsignedS       m_nColumns;
    stringstream    m_ssLabelBuff; 
    stringstream    m_ssSiteBuff; 
    stringstream    m_ssColIndxBuff; 
    stringstream    m_ssDataBuff; 

    std::vector<IntS>   m_activeSiteVector;
    std::vector<IntS>   m_loadedSiteVector;


};

extern GNUPlotFile GPFILE;  // global GNUPlotFile object
#endif


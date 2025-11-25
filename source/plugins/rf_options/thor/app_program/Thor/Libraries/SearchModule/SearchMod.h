#pragma once

#include <Unison.h>
#include <fstream>      // for file io
#include <sstream>      // stream class for strings
#include <string>

/*
 * SearchMod.h
 *
 *  110616  jj  initial version of search_module from Cadence
 *  171019  jj  improved version
 *
 */


////////////////////////////////////////////////////////////////////////////////
/*
    // turn on/off various search debug modes from opTool
    // modes are 0 = off, 1-15 = debug modes, >15 mode debug help
//        cout << " supported modes:  "<<endl;
//        cout << "  2#1xxx print number of steps     "<<endl;
//        cout << "  2#x1xx print summary             "<<endl;
//        cout << "  2#xx1x print step results        "<<endl;
//        cout << "  2#xxx1 plot  search              "<<endl;



//  example usage:

    SEARCHM.SetSearchModDebug   ( UnsignedS  searchDebugMode_opVar );     

    SEARCHM.LinearSearchBegin   ( startX , stopX , stepSizeX , targetY , toleranceY );
// OR    
    SEARCHM.SASearchBegin       ( startX , stopX , toleranceY, targetY , maxSteps, tnum);
//  SEARCHM.SkipMinMax          (	true );                               //start search in middle of range if the slope is known
// OR    
    SEARCHM.BinarySearchBegin   ( startX , stopX , toleranceX, targetY );
// OR    
    SEARCHM.NotchSearchBegin    ( startX , stopX ,  minStepX ,  stepfX=0.4  , maxSteps=100);
// OR    
    KeySearchBegin              ( startX,  stopX,  toleranceY,  targetY,  keyNumber,   maxSteps= 8);


    while (SEARCHM.searchNotDone){

        // apply SEARCHM.xForceValueMS to DUT
        // measure/simulate device output into measured_MS
        measured_MS = 5.0 * SEARCHM.xForceValueMS  + 20.;

        SEARCHM.SearchNext      ( measured_MS );
    }
    
    measured_MS =  SEARCHM.GetResultY  ();  // returns first found target value




//-----------------------------------------------------------------------------------    
//    SEARCHM.SetPersistenceOn        (0); //0 off 1 on
//
//    SEARCHM.SetSMPipeDebug          (0);//0 off, 1 to see gnuplot pipe
//    SEARCHM.SetPlotPath             ("");                                             // use default path in /tmp
//    SEARCHM.SetPlotPath             (SYS.GetProgramPath() + "../../tmp_gnuplot/");    // set custom path

//      plot key placement
//    SEARCHM.WriteToSMPipe       ("set key top    center\n");
//    SEARCHM.WriteToSMPipe       ("set key bottom center outside horizontal \n");
//SEARCHM.SetLineStyle        ( "w l");
//SEARCHM.SetLineStyle        ( "w fsteps");
//SEARCHM.SetLineStyle        ( "w impulses");

    
*/
////////////////////////////////////////////////////////////////////////////////


class SearchMod {
public:
 
// variables
//---------------------------------------------------------------------------------
    
    enum searchTypeEnum {
        SEARCH_BIN_MS                   , 
        SEARCH_LINEAR_MS                , 
        SEARCH_SA_MS                    , 
        SEARCH_SA_SMM_MS                , 
        SEARCH_NOTCH_MS                 , 
        SEARCH_KEY_MS                   , 
        SEARCH_NEWTON_MS                ,
    };

    enum searchResultEnum {
        TARGET_FOUND = 0                ,
        MIN_AND_MAX_PASSED              ,
        MIN_AND_MAX_FAILED              ,
        TARGET_NOT_FOUND                ,
        SLOPE_FAILED                    ,
        MIN_FAILED                      ,
        MAX_FAILED                      ,
    };
    
    enum searchSlopeEnum {
        NEGATIVE_SLOPE = 0             ,
        POSITIVE_SLOPE                 ,
    };

    bool        searchNotDone;
    FloatM      xForceValueMS;
//    FloatM  yFoundValueMS;

    // debug arrays
    FloatM1D    dbgErrMSa  ;   // common to all SearchMod classes
    FloatM1D    dbgXMSa    ;
    FloatM1D    dbgYMSa    ;
    FloatM1D    dbgXYMSa   ;

    FloatM1D    ptr_x_MSa      ;
    FloatM1D    ptr_y_MSa      ;
    FloatM1D    ptr_xy_MSa     ;


// methods
//---------------------------------------------------------------------------------
             SearchMod();
    virtual ~SearchMod();
    
    void    SetSearchModDebugMode   (UnsignedS  searchDebugMode_opVar);
    void    OnLoadSearchInit        (int keyAvgN = 6);         //clear search keys and set average
    
    bool    LinearSearchBegin       (FloatM startX, FloatM stopX, FloatM stepSizeX , FloatM targetY, FloatM toleranceY, unsigned maxSteps=100, IntS tnum = 0);
    bool    BinarySearchBegin       (FloatM startX, FloatM stopX, FloatM toleranceX, FloatM targetY,                    unsigned maxSteps=  8);
    bool    SASearchBegin           (FloatM startX, FloatM stopX, FloatM toleranceY, FloatM targetY,                    unsigned maxSteps=  8, IntS tnum = 0);
    bool    NotchSearchBegin        (FloatM startX, FloatM stopX, FloatM minStepX  , FloatM stepfX=0.4,                 unsigned maxSteps=  8);
    bool    KeySearchBegin          (FloatM startX, FloatM stopX, FloatM toleranceY, FloatM targetY, IntS  keyNumber,   unsigned maxSteps=  8);

    void    SkipMinMax              (bool       slopeIsPositive );

    void    SearchNext              (FloatM     measuredY );

    // get results
    bool    GetSearchNotDone        ()  {return     searchNotDone;};
    int     GetSearchIndex          ()  {return     m_searchIndex;};    // returns current seach step number
    IntM    GetNumberOfSearchSteps  ()  {return     m_searchStepsMS;};  // returns number of search steps (per site) required to find the target
    
    BoolM   GetTargetFound          ();
    IntM    GetSearchAlarm          ()  {return     m_searchAlarmMS;};
    FloatM  GetResultY              ()  {return     yResultMS;      }; // returns first found target value
    
    // set plot parameters    
    void    SetPersistenceOn        (bool      persistenceOn   = true );
    void    PlotTarget              (bool      plotTarget      = true );

    void    SetPlotPath             (StringS   plotDirPath );
    void    SetLineStyle            (StringS   lineStyle       = "w lp");

    void    SetSMPipeDebug          (BoolS     smPipeDebug);
    void    WriteToSMPipe           (StringS   PipeString);

    void    DeleteSearchDataFiles   ();
    
    // add columns        
    void    AddCol                  (StringS dataLabel , FloatS    dataValue, UnsignedS fieldWidth=10);
    void    AddCol                  (StringS dataLabel , FloatM    dataValue, UnsignedS fieldWidth=10);

    void    EndRow                  ();  
    //---------------------------------------------------------------------------------


private:
    //---------------------------------------------------------------------------------
    void    LinearSearchNext        ( FloatM measuredY );
    void    BinarySearchNext        ( FloatM measuredY );
    void    SASearchNext            ( FloatM measuredY );  
    void    SASkipMMSearchNext      ( FloatM measuredY );
    void    NotchSearchNext         ( FloatM measuredY );
    void    KeySearchNext           ( FloatM measuredY );  
    
    void    DbgPrintSrchStep    ( FloatM measuredY );
    void    DbgPrintSrchResult  ();    
    void    DbgPlotEnd          ( FloatM xMS, FloatM yMS, FloatM1D &xMSa, FloatM1D &yMSa, FloatM1D &xyMSa);    
    void    SaveData            ( StringS filePath      , FloatM1D xMSa , FloatM1D yMSa );
    void    StartGnuPlot        ();
    void    StopGNUPlot         ();
    void    ResizeDebugArrays   (unsigned maxSteps );

    void    StartDataBlock      ();
    
    //---------------------------------------------------------------------------------
    FILE    *GNUPlotPipe;
    StringS m_plotPath;
    StringS m_plotFileName;
    BoolS   m_smPipeDebug;

    bool    m_persistenceOn;
    bool    m_persistenceOnLast;
    IntS    m_persistenceOnCount;

    bool    m_plotTarget;
    StringS m_lineStyle;


    int     m_searchType;
    StringS m_searchTypeStr;
    int     m_searchIndex;
    int     m_searchMaxIndex;
    int     m_searchAlarm;

    int     m_searchDebugMode;              // 2#1xxx print numberOfSteps, 2#1xx print summary, 2#x1x print search steps  , 2#xx1 plot search
    bool    searchDbgPrintHeader;             
    int     m_headerSize;
    
    BoolM   searchNotDoneMS;

    IntM    m_searchStepsMS;
    IntM    m_searchAlarmMS;


    bool    searchMinPassed;
    bool    searchMaxPassed;

    BoolM   searchMinPassedMS;
    BoolM   searchMaxPassedMS;

    bool    searchSkipMinMax;
    bool    searchPositiveSlope;
 
    FloatM  xMinMS;
    FloatM  xMaxMS;
    FloatM  xStepMS;
    FloatM  xToleranceMS;

    FloatM  yTargetMS;
    FloatM  yToleranceMS;
    FloatM  yResultMS;

    FloatM  notchStepfMS;
    FloatM  notchMinStepMS;

    unsigned 	SEARCH_NOTCH_MAX_STEPS ;

    BoolS       m_startGplot; 

    BoolS               m_coutFileData;    
    BoolS               m_getHdr;
    BoolS               m_commentLine;
    UnsignedS           m_nColumns;
    UnsignedS           m_XcolI;
    std::stringstream   m_ssLabelBuff; 
    std::stringstream   m_ssSiteBuff; 
    std::stringstream   m_ssColIndxBuff; 
    std::stringstream   m_ssDataBuff; 
    
    std::vector<IntS>   m_activeSiteVector;
    std::vector<IntS>   m_loadedSiteVector;
   
 
    std::map < IntS , FloatM >      m_keyStart_map;     // store last startX value of search for each unique key
    IntS                            m_tnum;
    IntS                            m_keyNumber;
    IntS                            m_keyAvgN;

    StringS     DSTR;  // delimiter

};  // needs ";" at end of class

// ordinary functions :

extern SearchMod SEARCHM;  // create global SEARCHM

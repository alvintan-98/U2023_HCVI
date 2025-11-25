#ifndef SEARCHMOD_H_
#define SEARCHMOD_H_

#include <Unison.h>
#include <fstream>      // for file io



////////////////////////////////////////////////////////////////////////////////
/*

    SEARCHM.SetSearchModDebug   ( GetBoolOpVar("SearchModDebug") );     // turn on/off search debug from opTool

    SEARCHM.LinearSearchBegin   ( startX , stopX , stepSizeX , targetY , toleranceY );
// OR    
    SEARCHM.SASearchBegin       ( startX , stopX , toleranceY, targetY );
//  SEARCHM.SkipMinMax          (	true );                               //start search in middle of range
// OR    
    SEARCHM.BinarySearchBegin   ( startX , stopX , toleranceX, targetY );
// OR    
    SEARCHM.NotchSearchBegin    ( startX , stopX ,  minStepX ,  stepfX=0.4  , maxSteps=100);

    while (SEARCHM.searchNotDone){

        // apply SEARCHM.xForceValueMS to DUT
        // measure/simulate device output into measured_MS
        measured_MS = 5.0 * SEARCHM.xForceValueMS  + 20.;

        SEARCHM.SearchNext      ( measured_MS );
    }
    
    
//    SEARCHM.SetPersistenceOn        (0); //0 off 1 on
//
//    SEARCHM.SetSMPipeDebug          (0);//0 off, 1 to see gnuplot pipe
//    SEARCHM.SetPlotPath             ("");  // use default path in /tmp
//    SEARCHM.SetPlotPath             (SYS.GetProgramPath() + "../../tmp_gnuplot/"); // set custom path

//    SEARCHM.WriteToSMPipe       ("set key top    center\n");
//    SEARCHM.WriteToSMPipe       ("set key bottom center outside horizontal \n");
//SEARCHM.SetLineStyle        ( "w l");
//SEARCHM.SetLineStyle        ( "w fsteps");
//SEARCHM.SetLineStyle        ( "w impulses");

    
*/
////////////////////////////////////////////////////////////////////////////////


class SearchMod {
public:
 
    bool    searchNotDone;

    FloatM  xForceValueMS;

    //---------------------------------------------------------------------------------
             SearchMod();
    virtual ~SearchMod();
    
    void    SetSearchModDebugMode   (UnsignedS  searchDebugMode_opVar);
    
    bool    LinearSearchBegin       ( float  startX, float  stopX, float  stepSizeX , float  targetY, float  toleranceY, unsigned maxSteps=100);
    bool    LinearSearchBegin       ( FloatM startX, FloatM stopX, FloatM stepSizeX , FloatM targetY, FloatM toleranceY, unsigned maxSteps=100);

    bool    BinarySearchBegin       ( float  startX, float  stopX, float  toleranceX, float  targetY, unsigned maxSteps=20 );
    bool    BinarySearchBegin       ( FloatM startX, FloatM stopX, FloatM toleranceX, FloatM targetY, unsigned maxSteps=20 );

    bool    SASearchBegin           ( float  startX, float  stopX, float  toleranceY, float  targetY, unsigned maxSteps=30 );
    bool    SASearchBegin           ( FloatM startX, FloatM stopX, FloatM toleranceY, FloatM targetY, unsigned maxSteps=30 );

    void    SkipMinMax              (	bool    slopeIsPositive );

    bool    NotchSearchBegin        ( FloatM startX, FloatM stopX, FloatM minStepX  , FloatM stepfX=0.4  ,unsigned maxSteps=100);


    void    SearchNext              ( float  measuredY );
    void    SearchNext              ( FloatM measuredY );

    bool    GetSearchNotDone        ();
    int     GetSearchIndex          ();
    
    BoolM   GetTargetFound          ();
    IntM    GetSearchAlarm          ();  
    FloatM  GetResultY              ();  
    
    
    void    SetPersistenceOn        ( bool      persistenceOn   = true );
    void    PlotTarget              ( bool      plotTarget      = true );

    void    SetPlotPath             ( StringS   plotDirPath );
    void    SetLineStyle            ( StringS   lineStyle       = "w lp");

    void    SetSMPipeDebug          ( BoolS     smPipeDebug);
    void    WriteToSMPipe           ( StringS   PipeString);


    //---------------------------------------------------------------------------------

// variables
public:
    


    enum searchTypeEnum {
        SEARCH_BIN                      , 
        SEARCH_BIN_BOOLEAN              , 
        SEARCH_LINEAR                   , 
        SEARCH_SA                       , 
        SEARCH_NOTCH                    , 

        SEARCH_BIN_MS                   , 
        SEARCH_LINEAR_MS                , 
        SEARCH_SA_MS                    , 
        SEARCH_SA_SMM_MS                , 
        SEARCH_NOTCH_MS                 , 
        SEARCH_SC_MS                    , 
        SEARCH_RF_MS                    , 
        SEARCH_MRF_MS                   , 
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
  
    
//const 	int     POSITIVE_SLOPE                  = true;
//const 	int     NEGATIVE_SLOPE                  = false;


    // debug arrays
    FloatM1D    dbgErrMSa  ; 
    FloatM1D    dbgXMSa    ;
    FloatM1D    dbgYMSa    ;
    FloatM1D    dbgXYMSa   ;

    FloatM1D    ptr_x_MSa      ;
    FloatM1D    ptr_y_MSa      ;
    FloatM1D    ptr_xy_MSa     ;


private:
    //---------------------------------------------------------------------------------
    void    LinearSearchNext        ( float  measuredY );
    void    LinearSearchNext        ( FloatM measuredY );
    void    BinarySearchNext        ( float  measuredY );
    void    BinarySearchNext        ( FloatM measuredY );
    void    SASearchNext            ( float  measuredY );  
    void    SASearchNext            ( FloatM measuredY );  
    void    SASkipMMSearchNext      ( FloatM measuredY );
    void    NotchSearchNext         ( FloatM measuredY );
    
    void    DbgPrintSrchStep    ( FloatM measuredY );
    void    DbgPrintSrchResult  ( FloatM measuredY );    
    void    DbgPlotEnd          ( FloatM xMS, FloatM yMS, FloatM1D &xMSa, FloatM1D &yMSa, FloatM1D &xyMSa);    
    void    SaveData            ( StringS filePath      , FloatM1D xMSa , FloatM1D yMSa );
    void    StartGnuPlot        ();

    void    ResizeDebugArrays   (unsigned maxSteps );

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

    int     m_searchDebugMode;              // 2#1xx print summary, 2#x1x print search steps  , 2#xx1 plot search
    bool    searchDbgPrintHeader;             

    BoolM   searchNotDoneMS;

    IntM    m_searchIndexMS;
    IntM    m_searchAlarmMS;


    bool    searchMinPassed;
    bool    searchMaxPassed;

    BoolM   searchMinPassedMS;
    BoolM   searchMaxPassedMS;

    bool    searchSkipMinMax;
    bool    searchPositiveSlope;

    float   xMin;
    float   xMax;
    float   xStep;
    float   xForceValue;
    float   xTolerance;

    float   yTarget;
    float   yTolerance;
 
    FloatM  xMinMS;
    FloatM  xMaxMS;
    FloatM  xStepMS;
    FloatM  xToleranceMS;

    FloatM  yTargetMS;
    FloatM  yToleranceMS;
    FloatM  yResultMS;

    FloatM  notchStepfMS;
    FloatM  notchMinStepMS;

    unsigned 	SEARCH_LINEAR_MAX_STEPS; //maximum number of search steps can be reset in *Begin call
    unsigned 	SEARCH_BIN_MAX_STEPS   ;
    unsigned 	SEARCH_SA_MAX_STEPS    ;
    unsigned 	SEARCH_NOTCH_MAX_STEPS ;

};  // needs ";" at end of class

// ordinary functions :

extern SearchMod SEARCHM;  // create global SEARCHM

#endif /* SEARCHMOD_H_ */

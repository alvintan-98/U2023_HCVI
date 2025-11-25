/*
 * SearchMod.cpp
 *
 *  110616  jj  initial version of search_module from Cadence
 *  171019  jj  improved version
 *
 */

#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
#include <dirent.h>  //opendir

#include <vector>
#include <algorithm>
 
#include "SearchMod.h"

#define FW               10   // field width for cout
#define PRECISION         3   // setprecision(PRECISION) for cout 
#define HW               30   // header field width for cout

#define FW1             13   // field width for cout
#define HW1             20   // header field width for cout


using namespace std;

// global in this cpp file.
// common to all SearchMod classes
 
 
SearchMod SEARCHM;  // global search object

///////////////////////////////////////////////////////////////////////
        SearchMod::SearchMod    () {
 
            OnLoadSearchInit         ();

            m_persistenceOnLast     = false;
            m_persistenceOn         = false;
            m_persistenceOnCount    = 0;
            
            m_plotTarget            = false;

            m_plotPath              = "/tmp/";
            m_plotFileName          = "SearchModData";
            
            m_coutFileData          = false; // print file data to cout   
            
            SetSMPipeDebug      (0); //0 off, 1 to see gnuplot pipe
            
            m_startGplot = true;
            StartGnuPlot        ();

            ptr_x_MSa.Resize    (1);
            ptr_y_MSa.Resize    (1);
            ptr_xy_MSa.Resize   (2);
            
            ptr_x_MSa   = 0.;
            ptr_y_MSa   = 0.;
            ptr_xy_MSa  = 0.;
 
            DSTR        = ",";          // delimiter
            m_tnum      = 0;          
//            OnLoadSearchInit  ();         
}
        SearchMod::~SearchMod   () {
            if (!m_startGplot){
                StopGNUPlot();
            }
}
///////////////////////////////////////////////////////////////////////

void    SearchMod::SetSearchModDebugMode    (UnsignedS  searchDebugMode_opVar){

    if ( (searchDebugMode_opVar<0) || (searchDebugMode_opVar>15) ) {

        cout <<endl<<"### searchDebugMode_opVar  " << searchDebugMode_opVar << " is not valid from "<< __func__ <<" ###"<<endl;
        cout << " supported modes:  "<<endl;
        cout << "  2#1xxx print number of steps     "<<endl;
        cout << "  2#x1xx print summary             "<<endl;
        cout << "  2#xx1x print search steps        "<<endl;
        cout << "  2#xxx1 plot  search              "<<endl;

        searchDebugMode_opVar = 0;
    }


    m_searchDebugMode = searchDebugMode_opVar;
//    m_searchDebugMode = 0; //TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT

}
void    SearchMod::OnLoadSearchInit         (int keyAvgN){

    // clear maps
    m_keyStart_map.clear();      // store last startX value of search for each unique key
    StartDataBlock      ();

//cout<<"\nInitializing m_keyStart_map"<<endl;
//for (std::map< IntS , FloatM >::iterator it=m_keyStart_map.begin(); it!=m_keyStart_map.end();++it)
//    cout << it->first << " => "<< it->second <<endl;



    // set number of averages for key search
    if (keyAvgN<=0) {keyAvgN = 1;}
    m_keyAvgN = keyAvgN;
};
///////////////////////////////////////////////////////////////////////
bool    SearchMod::LinearSearchBegin    (FloatM startX, FloatM stopX, FloatM stepSizeX,  FloatM targetY, FloatM toleranceY, unsigned maxSteps, IntS tnum){
//----------------------------------------------------------------------------------------

    m_lineStyle = "w l";  // "w l" , "w p", "w lp" 

    // loop control
    m_searchType            = SEARCH_LINEAR_MS;
    m_searchTypeStr         = "LinerSearch";
    m_searchAlarmMS         = TARGET_NOT_FOUND;
    searchDbgPrintHeader    = true;
    searchNotDone           = true;
    searchNotDoneMS         = true;
    m_searchIndex           = 0;
    m_searchStepsMS         = 0;
    m_searchMaxIndex        = 0;    //max number of search steps for all sites
    IntM    searchMaxIndexMS;         //max number of search steps per site
    m_tnum                  = tnum;
    
    // save search X parameters
    xMinMS              = startX;
    xMaxMS              = stopX	;
    xForceValueMS       = xMinMS;
    FloatM  rangeMS     = xMaxMS - xMinMS;

    // save search Y parameters
    yTargetMS           = targetY;
    yToleranceMS        = toleranceY;
    for(SiteIter si = LoadedSites.Begin(); !si.End(); ++si){
        yResultMS[*si] =  9999.0;			// Initialize Search result in case of error
    }

    // find search step size ---------------------------
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {

        xStepMS             [*si] = abs(stepSizeX[*si]);
        
        if ( xStepMS[*si] == 0 )  xStepMS[*si]=1.0;  // guard against zero step size
     
        if ( ( (int) abs( rangeMS[*si]/xStepMS[*si] ) +1 )> (maxSteps) ){
            xStepMS         [*si]   = abs((rangeMS[*si])/double(maxSteps));  // autorange step size
            searchMaxIndexMS[*si]   = maxSteps-1;
        }
        else if( abs(rangeMS[*si]) == 0.0 ){
            xStepMS         [*si]   = 1.0;                                 // startX = stopX
            searchMaxIndexMS[*si]   = 1;
        }
        else if( abs(rangeMS[*si]) < abs(xStepMS[*si]) ){
            xStepMS         [*si]   = rangeMS[*si];                                 // adjust step size to range
            searchMaxIndexMS[*si]   = 2;
        }
        else{
            searchMaxIndexMS[*si]   = (int) abs((rangeMS[*si])/xStepMS[*si]) +1;    // use requested step size
        }

        if(searchMaxIndexMS[*si] > m_searchMaxIndex)
            m_searchMaxIndex = searchMaxIndexMS[*si]; // select max number of steps for all sites
    }

//cout<< " m_searchMaxIndex = "<< m_searchMaxIndex<<endl;

ResizeDebugArrays( m_searchMaxIndex );

    
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        if ( xMinMS[*si] > xMaxMS[*si] ) xStepMS[*si] = - xStepMS[*si]; //   step down     
    }
    
    return(searchNotDone);
}


bool    SearchMod::BinarySearchBegin    (FloatM startX, FloatM stopX, FloatM toleranceX, FloatM targetY,                    unsigned maxSteps){	
//----------------------------------------------------------------------------------------
/* Set up Binary search parameters
startX      //minimum search range
stopX	     //maximum search range
toleranceX  //search stops when the forceX step size reaches the toleranceX
targetY     //search value on y axis
*/
    ResizeDebugArrays( maxSteps );

    m_lineStyle             = "w p";  // "w l" , "w p", "w lp" 

    // loop control
    m_searchType			     = SEARCH_BIN_MS;
    m_searchTypeStr         = "BinarySearch";
    m_searchAlarmMS         = TARGET_NOT_FOUND;
    searchNotDone           = true;
    searchNotDoneMS         = true;
    searchDbgPrintHeader    = true;
    m_searchStepsMS         = 0;
    m_searchIndex			     = 0;
    m_searchMaxIndex        = maxSteps;
    searchSkipMinMax        = false;

    // save search X parameters
    xMinMS          = startX;
    xMaxMS          = stopX	;
    xForceValueMS   = xMinMS;				// start with minimum value
    xToleranceMS    = toleranceX;
    xStepMS         = (xMaxMS-xMinMS)/2.;	// set step size
    
    // save search Y parameters
    yTargetMS		    = targetY;
    for(SiteIter si = LoadedSites.Begin(); !si.End(); ++si){
        yResultMS[*si] =  9999.0;			// Initialize Search result in case of error
    }

//    if (search_debug_print)
//        searchDbgPrintHeader = true;	// print header

    return (searchNotDone);

}



bool    SearchMod::SASearchBegin        (FloatM startX, FloatM stopX, FloatM toleranceY, FloatM targetY,                    unsigned maxSteps, IntS tnum){	
//----------------------------------------------------------------------------------------
/* 
Set up Sucessive Aproximation (SA) search parameters
startX     starting value of search
stopX      maximum end value of search 
toleranceY tolerance of the target measure value
targetY    search will terminate once targetY+-toleranceY is reached 
*/
    ResizeDebugArrays( maxSteps );

    m_lineStyle             = "w p";  // "w l" , "w p", "w lp" 

    // loop control
    m_searchType			     = SEARCH_SA_MS;
    m_searchTypeStr         = "SASearch";
    m_searchAlarmMS         = TARGET_NOT_FOUND;
    searchNotDone           = true;
    searchNotDoneMS         = true;
    searchDbgPrintHeader    = true;
    m_searchStepsMS         = 0;
    m_searchIndex			     = 0;
    m_searchMaxIndex        = maxSteps;
    searchSkipMinMax        = false;
    m_tnum                  = tnum;
    
    // save search X parameters
    xMinMS          = startX;
    xMaxMS          = stopX	;
    xStepMS         = (xMaxMS-xMinMS)/2.;	// set step size
    xForceValueMS   = xMinMS;				// start with minimum value
  
    // save search Y parameters
    yTargetMS		    = targetY;
    yToleranceMS    = toleranceY;
    for(SiteIter si = LoadedSites.Begin(); !si.End(); ++si){
        yResultMS[*si] =  9999.0;			// Initialize Search result in case of error
    }

    return (searchNotDone);
}


void    SearchMod::SkipMinMax           (bool   slopeIsPositive ){
//----------------------------------------------------------------------------------------
/*
Allows skipping the min and max measurement if slope is provided.
BinarySearchBegin must be executed before this function.
*/
    m_searchStepsMS         = 0;

    switch (m_searchType){
        case (SEARCH_BIN_MS):      
            m_searchTypeStr = "BinarySearch";
            xForceValueMS   = (xMaxMS-xMinMS)/2. + xMinMS;  // start with center value
            xStepMS         = (xMaxMS-xMinMS)/4.;           // set step size

            searchPositiveSlope = slopeIsPositive;
            if ( not (searchPositiveSlope))
                xStepMS = -xStepMS;

            searchSkipMinMax    = true;
            m_searchIndex       = 2;				        //skip measurement of min,max values
            break ;
        case (SEARCH_SA_MS):      
            m_searchType    = SEARCH_SA_SMM_MS;
            m_searchTypeStr = "SASearchSMM";        
            // make  xMinMS < xMaxMS
            for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
                if (xMinMS[*si]>xMaxMS[*si]){
                    double  t   = xMaxMS[*si];
                    xMaxMS[*si] = xMinMS[*si];
                    xMinMS[*si] = t;
                }
            }
            xForceValueMS   = (xMaxMS-xMinMS)/2. + xMinMS;  // start with center value

            searchPositiveSlope = slopeIsPositive;
            if ( not (searchPositiveSlope))
                xStepMS = -xStepMS;
            break ;
        default:
            cout << "use of 'SkipMinMax' not applicable" << endl;   
    }

}

 
bool    SearchMod::NotchSearchBegin     (FloatM startX, FloatM stopX, FloatM minStepX  , FloatM stepfX ,                     unsigned maxSteps){	
//----------------------------------------------------------------------------------------
/* 
startX      starting value of search
stopX       maximum end value of search 
minStepX    search stops when minimum step size is reached
stepfX      search step should be  >0. and < 0.5, default 0.4
maxSteps    maximum allowed steps for the search
*/
    SEARCH_NOTCH_MAX_STEPS = maxSteps; //maximum number of search steps
    ResizeDebugArrays( maxSteps );

    m_lineStyle             = "w p";  // "w l" , "w p", "w lp" 

    // loop control
    m_searchType			     = SEARCH_NOTCH_MS;
    m_searchTypeStr         = "NotchSearch";
    searchNotDone           = true;
    searchNotDoneMS         = true;
    searchDbgPrintHeader    = true;
    m_searchStepsMS         = 0;
    m_searchIndex			     = 0;
    m_searchMaxIndex        = maxSteps;
    m_searchAlarm           = TARGET_FOUND;
    m_searchAlarmMS         = TARGET_FOUND;

    // save search X parameters
    xMinMS          = startX;
    xMaxMS          = stopX	;
    xForceValueMS   = xMinMS;				      // start with minimum value
    xStepMS         = (xMaxMS-xMinMS)/2.;	// set step size
    
    // save search Y parameters 
    //should check parameters
//    if ((minStepX > 0.0) && (minStepX < 0.5)){ }
//    else                      {stepfX = 0.4;}  //???????????????
    
    notchStepfMS    = stepfX;
    notchMinStepMS  = minStepX;
    
    return (searchNotDone);
}


bool    SearchMod::KeySearchBegin       (FloatM startX, FloatM stopX, FloatM toleranceY, FloatM targetY, IntS  keyNumber,    unsigned maxSteps){	
//----------------------------------------------------------------------------------------
/* 
Set up keyed search parameters
startX      starting value of search
stopX       maximum end value of search 
toleranceY  tolerance of the target measure value
targetY     search will terminate once targetY +/- toleranceY is reached 
keyNumber   unique map key for each search to store next search value. test number is typicaly used as a key
*/
    ResizeDebugArrays( maxSteps );

    m_lineStyle             = "w p";  // "w l" , "w p", "w lp" 

    // loop control
    m_searchType			     = SEARCH_KEY_MS;
    m_searchTypeStr         = "KeySearch";
    m_searchAlarmMS         = TARGET_NOT_FOUND;
    searchNotDone           = true;
    searchNotDoneMS         = true;
    searchDbgPrintHeader    = true;
    m_searchStepsMS         = 0;
    m_searchIndex			     = 0;
    m_searchMaxIndex        = maxSteps;
    searchSkipMinMax        = false;


    m_keyNumber     = keyNumber;
    
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        if (startX[*si] < stopX[*si])    {xMinMS[*si] = startX[*si]; xMaxMS = stopX [*si]	;}
        else                             {xMinMS[*si] = stopX [*si]; xMaxMS = startX[*si]	;}     
    }
    
//BoolS   aa ;
//aa = m_keyStart_map.find ( m_keyNumber ) != m_keyStart_map.end ( ) ;
//cout << "m_keyStart_map         " <<  aa  <<endl;
//cout << "m_keyStart_map_count   " <<  m_keyStart_map.count(m_keyNumber)  <<endl;

if(0){
    cout<<"\nm_keyStart_map contents"<<endl;
    for (std::map< IntS , FloatM >::iterator it=m_keyStart_map.begin(); it!=m_keyStart_map.end();++it)
        cout << it->first << " => "<< it->second <<endl;
}
    
    // save search X parameters    
    if ( m_keyStart_map.find ( m_keyNumber ) != m_keyStart_map.end ( ) ){
        xForceValueMS   = m_keyStart_map  [m_keyNumber];    // start with last search X value
    }else{
        // xForceValueMS   = startX;     // start with startX X value                   
        xForceValueMS   = xMinMS + (xMaxMS-xMinMS)/2;  // start with mid X value      
    }
   
    // save search Y parameters
    yTargetMS		    = targetY;
    yToleranceMS    = toleranceY;
    for(SiteIter si = LoadedSites.Begin(); !si.End(); ++si){
        yResultMS[*si] =  9999.0;			// Initialize Search result in case of error
    }

    return (searchNotDone);
}
///////////////////////////////////////////////////////////////////////////////////////

void    SearchMod::SearchNext           (FloatM measuredY ){
//----------------------------------------------------------------------------------------
    // DEBUG PRINT AND PLOT
    DbgPrintSrchStep    ( measuredY );

//cout<< "   m_searchIndex, m_searchMaxIndex  "<<   m_searchIndex <<" "<< m_searchMaxIndex<<endl;
    if (m_searchIndex == m_searchMaxIndex-1) {
        // max number of steps reached
        for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
            if (searchNotDoneMS [*si]){
                yResultMS       [*si] = measuredY[*si];  // save last measured value
                m_searchStepsMS [*si] = m_searchIndex+1;
                if  ( abs(measuredY[*si]-yTargetMS [*si]) < yToleranceMS [*si] ) { 
                   // clear alarm if the last value passed
//cout<< " last value alarm clear   error, yToleranceMS  "<<   abs(measuredY[*si]-yTargetMS [*si]) <<" "<< yToleranceMS [*si]<<endl;
                    searchNotDoneMS [*si]   = false ; 	    //search finished on this site
                    m_searchAlarmMS [*si]   = TARGET_FOUND;                 
                }
            }
        }                    
        searchNotDone = false;                          // finished search
        
        
    }else {
        //SET NEXT SEARCH VALUE
        switch (m_searchType){
            case (SEARCH_LINEAR_MS) :   LinearSearchNext    ( measuredY );  break;
            case (SEARCH_BIN_MS)    :   BinarySearchNext    ( measuredY );  break;
            case (SEARCH_SA_MS)     :   SASearchNext        ( measuredY );  break;
            case (SEARCH_SA_SMM_MS) :   SASkipMMSearchNext  ( measuredY );  break;
            case (SEARCH_NOTCH_MS)  :   NotchSearchNext     ( measuredY );  break;
            case (SEARCH_KEY_MS)    :   KeySearchNext       ( measuredY );  break;
            default:
                cout<<left<< setw(15)<<"MOO m_searchType";
                searchNotDone   = false ;
                break;
        }
    }

    DbgPrintSrchResult  ();

    // plot data at end of search
    if ((m_searchDebugMode & 1) && (!searchNotDone)){
        DbgPlotEnd         ( xForceValueMS, measuredY, dbgXMSa, dbgYMSa, dbgXYMSa); 
    }
  
}
///////////////////////////////////////////////////////////////////////////////////////

void    SearchMod::LinearSearchNext     (FloatM measuredY ){
//----------------------------------------------------------------------------------------

    searchNotDone = false ; 		        //   set to exit search
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        if (searchNotDoneMS[*si]){
            if  ( abs(measuredY[*si]-yTargetMS [*si]) > yToleranceMS [*si] ) { 
                searchNotDone = true ;      // not done yet
                xForceValueMS   [*si] = xForceValueMS[*si] + xStepMS[*si];  // set up next search point
            }else{            
                searchNotDoneMS [*si] = false ; 		      //search finished on this site
                m_searchStepsMS [*si] = m_searchIndex+1;
                yResultMS       [*si] = measuredY[*si];  // save found target
                m_searchAlarmMS [*si] = TARGET_FOUND;
            }
        }
    }
   
    m_searchIndex = m_searchIndex + 1;
    return;
}




void    SearchMod::BinarySearchNext     (FloatM measuredY ){
//----------------------------------------------------------------------------------------

    FloatM errorMS  = 0.;
    searchNotDone   = false ; 						//  initialize

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        errorMS[*si] = measuredY [*si] - yTargetMS [*si];

        if 			  (m_searchIndex == 0 ){ 				        //  min value was tested
            // CHECK IF MIN VALUE PASSED
            if ( measuredY[*si] < yTargetMS[*si])
                searchMinPassedMS[*si] = true;
            else
                searchMinPassedMS[*si] = false;

            xForceValueMS   [*si]   = xMaxMS[*si];     // set up for max value
            searchNotDoneMS [*si]   = true;

        }else if 	(m_searchIndex == 1 ){ 				        //  max value was tested
            // CHECK IF MAX VALUE PASSED
            if ( measuredY[*si] < yTargetMS[*si])
                searchMaxPassedMS[*si] = true;
            else
                searchMaxPassedMS[*si] = false;

            // SET UP NEXT SEARCH POINT
            if 		( searchMinPassedMS[*si] && searchMaxPassedMS[*si] ){             //  search failed
                searchNotDoneMS [*si]   = false;
                m_searchStepsMS [*si]   = m_searchIndex+1;
                m_searchAlarmMS [*si]   = MIN_AND_MAX_PASSED;
            }
            else if  ( not(searchMinPassedMS[*si]) && not(searchMaxPassedMS[*si]) ){ //  search failed
                searchNotDoneMS [*si]   = false;
                m_searchStepsMS [*si]   = m_searchIndex+1;
                m_searchAlarmMS [*si]   = MIN_AND_MAX_FAILED;
            }
            else if  ( searchMinPassedMS[*si] ){ 				//  curve slope is positive
                xForceValueMS   [*si]   = xForceValueMS[*si]-xStepMS[*si];
                xStepMS         [*si]   = xStepMS[*si]/2.;
                searchNotDoneMS [*si]   = true;
            }
            else{ 				                              //  curve slope is negative
                xForceValueMS   [*si]   = xForceValueMS[*si]-xStepMS[*si];
                xStepMS         [*si]   = -xStepMS[*si]/2.;
                searchNotDoneMS [*si]   = true;
            }
            
        }else if  (abs(errorMS[*si]) > xToleranceMS[*si])  {    //&& (m_searchIndex < SEARCH_BIN_MAX_STEPS))

            // SET UP NEXT SEARCH POINT (3rd and up)
            if (measuredY[*si] < yTargetMS[*si])
                xForceValueMS[*si] 	= xForceValueMS[*si]+xStepMS[*si];
            else
                xForceValueMS[*si] 	= xForceValueMS[*si]-xStepMS[*si];

            xStepMS         [*si]   = xStepMS[*si]/2.;
            searchNotDoneMS [*si]   = true;
        }else{												//SEARCH IS DONE
            //m_searchAlarm     = TARGET_FOUND;     // already set thus not needed
            searchNotDoneMS [*si]   = false ; 	    //  exit
            m_searchStepsMS [*si]   = m_searchIndex+1;
        }
        // set overall search status
        if (searchNotDoneMS[*si])
            searchNotDone = true;
    } //si
    m_searchIndex = m_searchIndex + 1;


}

void    SearchMod::SASearchNext         (FloatM measuredY ){
//----------------------------------------------------------------------------------------

    static FloatM    x1MS;
    static FloatM    x2MS;
    static FloatM    y1MS;
    static FloatM    y2MS;
           double    num;
           double    dnum;
           double    slope;
           double    b;

    searchNotDone   = false ;
    
//cout<<searchNotDone<<endl;  //TTTTTTTTTTTTTTTTT

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {

        if        (m_searchIndex == 0 ){          //  min value was tested
            // CHECK IF MIN VALUE PASSED
            if ( measuredY[*si] < yTargetMS [*si])  searchMinPassedMS [*si] = true;
            else                                    searchMinPassedMS [*si] = false;
            
            x1MS [*si] = xForceValueMS  [*si];    //save results
            y1MS [*si] = measuredY      [*si];
            
            xForceValueMS   [*si] = xMaxMS [*si]; // set up for max value
            searchNotDoneMS [*si] = true;
        }else if 	(m_searchIndex == 1 ){           //  max value was tested
            // CHECK IF MAX VALUE PASSED
            if ( measuredY[*si] < yTargetMS [*si])  searchMaxPassedMS [*si] = true;
            else                                    searchMaxPassedMS [*si] = false;

            if (y1MS [*si] < measuredY      [*si]){                    //save results
                x2MS [*si] = xForceValueMS  [*si];
                y2MS [*si] = measuredY      [*si];
            } else{
                x2MS [*si] = x1MS [*si];
                y2MS [*si] = y1MS [*si];
                x1MS [*si] = xForceValueMS  [*si];
                y1MS [*si] = measuredY      [*si];
            }

            if 		    ( searchMinPassedMS [*si] && searchMaxPassedMS [*si] ){           //  search failed
                searchNotDoneMS [*si]   = false;
                m_searchStepsMS [*si]   = m_searchIndex+1;
                yResultMS       [*si]   = measuredY[*si];
                m_searchAlarmMS [*si]   = MIN_AND_MAX_PASSED;
            } else if  ( not(searchMinPassedMS [*si]) && not(searchMaxPassedMS [*si]) ){ //  search failed
                searchNotDoneMS [*si]   = false;
                m_searchStepsMS [*si]   = m_searchIndex+1;
                yResultMS       [*si]   = measuredY[*si];
                m_searchAlarmMS [*si]   = MIN_AND_MAX_FAILED;
            } else {                                              // calc next xForceValue
                num   = y2MS [*si] - y1MS [*si];       
                dnum  = x2MS [*si] - x1MS [*si];
                if ((num == 0.0) || (dnum == 0.0)){
                    searchNotDoneMS [*si]   = false;
                    m_searchStepsMS [*si]   = m_searchIndex+1;
                    yResultMS       [*si]   = measuredY[*si];
                    m_searchAlarmMS [*si]   = SLOPE_FAILED;
                } else {
                    slope               = num/dnum;
                    b                   = ((y2MS [*si] + y1MS [*si]) - slope * (x2MS [*si] + x1MS [*si]))/2.;
                    xForceValueMS [*si] = (yTargetMS [*si] - b)/slope;
                }
            }
        }
        else if (searchNotDoneMS [*si]){
        
            if   (abs(measuredY[*si]-yTargetMS [*si]) > yToleranceMS [*si]){ 

//cout<< "   error, yToleranceMS  "<<   abs(measuredY[*si]-yTargetMS [*si]) <<" "<< yToleranceMS [*si]<<endl;

                // SET UP NEXT SEARCH POINT            
                if (measuredY[*si] > yTargetMS [*si]){
                    x2MS [*si] = xForceValueMS [*si];
                    y2MS [*si] = measuredY[*si];        
                }else{
                    x1MS [*si] = xForceValueMS  [*si];
                    y1MS [*si] = measuredY      [*si];
                }
                num   = y2MS [*si] - y1MS [*si];       
                dnum  = x2MS [*si] - x1MS [*si];
                if ((num == 0.0) || (dnum == 0.0)){
                    // guard against bad slope
                    searchNotDoneMS [*si]   = false;
                    m_searchStepsMS [*si]   = m_searchIndex+1;
                    yResultMS       [*si]   = measuredY[*si];
                    m_searchAlarmMS [*si]   = SLOPE_FAILED;
                }else{
                    slope               = num/dnum;
                    b                   = ((y2MS [*si] + y1MS [*si]) - slope * (x2MS [*si] + x1MS [*si]))/2.;
                    xForceValueMS [*si] = (yTargetMS [*si] - b)/slope;
                }                
            } else{												                   
                //Target was found
                searchNotDoneMS [*si]   = false ; 	    //search finished on this site
                m_searchStepsMS [*si]   = m_searchIndex+1;
                yResultMS       [*si]   = measuredY[*si];
                m_searchAlarmMS [*si]   = TARGET_FOUND;   
            }
        }
        // set overall search status
        if (searchNotDoneMS[*si])   searchNotDone = true;
    }  

    m_searchIndex  	+=  1; 
}

void    SearchMod::SASkipMMSearchNext   (FloatM measuredY ){
//----------------------------------------------------------------------------------------

    static FloatM    x1MS;
    static FloatM    x2MS;
    static FloatM    y1MS;
    static FloatM    y2MS;
           double    num;
           double    dnum;
           double    slope;
           double    b;

    searchNotDone   = false ;

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {

        if      (m_searchIndex == 0 ){          //  MID value was tested
            if      ( abs(measuredY [*si] - yTargetMS [*si]) < yToleranceMS [*si] ){
                searchNotDoneMS [*si] = false;  //target found on first try
                m_searchStepsMS [*si] = m_searchIndex+1;
                yResultMS       [*si] = measuredY[*si];
                m_searchAlarmMS [*si] = TARGET_FOUND;
            } else{
                x1MS [*si] = xForceValueMS  [*si];                       //save results
                y1MS [*si] = measuredY      [*si];
                searchNotDoneMS [*si] = true;
                
//                if (searchPositiveSlope ^ (measuredY[*si] > yTargetMS[*si])){
                if (searchPositiveSlope != (measuredY[*si] > yTargetMS[*si])){      // != used as XOR
                    xForceValueMS     [*si] = xMaxMS [*si]; //set up for max value               		// set up for max value
                    searchMinPassedMS [*si] = true;
                    searchMaxPassedMS [*si] = false;              
                } else{
                    xForceValueMS     [*si] = xMinMS [*si]; //set up for min value               		// set up for max value
                    searchMinPassedMS [*si] = false;
                    searchMaxPassedMS [*si] = true;                              
                }                
            }
        }
        else if (m_searchIndex == 1 ){          //  max or nin value was tested
            if  (!searchNotDoneMS [*si])
                break;       //target already found

            if(searchPositiveSlope != (measuredY[*si] > yTargetMS[*si]))    searchMaxPassedMS [*si] = true;
            else                                                            searchMinPassedMS [*si] = true;

            if ( abs(measuredY  [*si] - yTargetMS [*si]) < yToleranceMS [*si] ){
                searchNotDoneMS [*si] = false;  //target found on second try
                m_searchStepsMS [*si] = m_searchIndex+1;
                yResultMS       [*si] = measuredY[*si];
            } else{
                if (y1MS [*si] < measuredY      [*si]){   //save results
                    x2MS [*si] = xForceValueMS  [*si];
                    y2MS [*si] = measuredY      [*si];
                } else{
                    x2MS [*si] = x1MS [*si];
                    y2MS [*si] = y1MS [*si];
                    x1MS [*si] = xForceValueMS  [*si];
                    y1MS [*si] = measuredY      [*si];
                }
            }

            if 		( searchMinPassedMS [*si] && searchMaxPassedMS [*si] ){              //  search failed
                searchNotDoneMS [*si]   = false;
                m_searchStepsMS [*si]   = m_searchIndex+1;
                yResultMS       [*si]   = measuredY[*si];
                m_searchAlarmMS [*si]   = MIN_AND_MAX_PASSED;
            } else if  ( not(searchMinPassedMS [*si]) && not(searchMaxPassedMS [*si]) ){ //  search failed
                searchNotDoneMS [*si]   = false;
                m_searchStepsMS [*si]   = m_searchIndex+1;
                yResultMS       [*si]   = measuredY[*si];
                m_searchAlarmMS [*si]   = MIN_AND_MAX_FAILED;
            } else{                                              // calc next xForceValue
                num   = y2MS [*si] - y1MS [*si];       
                dnum  = x2MS [*si] - x1MS [*si];
                if ((num == 0.0) || (dnum == 0.0)){
                    searchNotDoneMS [*si]   = false;
                    m_searchStepsMS [*si]   = m_searchIndex+1;
                    yResultMS       [*si]   = measuredY[*si];
                    m_searchAlarmMS [*si]   = SLOPE_FAILED;
                } else{
                    slope               = num/dnum;
                    b                   = ((y2MS [*si] + y1MS [*si]) - slope * (x2MS [*si] + x1MS [*si]))/2.;
                    xForceValueMS [*si] = (yTargetMS [*si] - b)/slope;
                }
            }
        }
        else if (searchNotDoneMS [*si]){
        
            if   (abs(measuredY[*si]-yTargetMS [*si]) > yToleranceMS [*si]){ 

//cout<< "   error, yToleranceMS  "<<   abs(measuredY[*si]-yTargetMS [*si]) <<" "<< yToleranceMS [*si]<<endl;

                // SET UP NEXT SEARCH POINT            
                if (measuredY[*si] > yTargetMS [*si]){
                    x2MS [*si] = xForceValueMS [*si];
                    y2MS [*si] = measuredY[*si];        
                }else{
                    x1MS [*si] = xForceValueMS  [*si];
                    y1MS [*si] = measuredY      [*si];
                }
                num   = y2MS [*si] - y1MS [*si];       
                dnum  = x2MS [*si] - x1MS [*si];
                if ((num == 0.0) || (dnum == 0.0)){
                    // guard against bad slope
                    searchNotDoneMS [*si]   = false;
                    m_searchStepsMS [*si]   = m_searchIndex+1;
                    yResultMS       [*si]   = measuredY[*si];
                    m_searchAlarmMS [*si]   = SLOPE_FAILED;
                }else{
                    slope               = num/dnum;
                    b                   = ((y2MS [*si] + y1MS [*si]) - slope * (x2MS [*si] + x1MS [*si]))/2.;
                    xForceValueMS [*si] = (yTargetMS [*si] - b)/slope;
                }                
            } else{												                   
                //Target was found
                searchNotDoneMS [*si]   = false ; 	    //search finished on this site
                m_searchStepsMS [*si]   = m_searchIndex+1;
                yResultMS       [*si]   = measuredY[*si];
                m_searchAlarmMS [*si]   = TARGET_FOUND;   
            }
        }
        // set overall search status
        if (searchNotDoneMS[*si])   searchNotDone = true;
    }  
              

    m_searchIndex  	= m_searchIndex + 1;

}



void    SearchMod::NotchSearchNext      (FloatM measuredY ){
//----------------------------------------------------------------------------------------

    static FloatM    x1MS;
    static FloatM    x2MS;
    static FloatM    y1MS;
    static FloatM    y2MS;
    static UnsignedM nextIMS;
           FloatS    xRange;

    searchNotDone   = false ;

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {

        if      (m_searchIndex == 0 ){              
            //  min value was tested           
            x1MS [*si] = xForceValueMS  [*si];      // save results
            y1MS [*si] = measuredY      [*si];
            
            xForceValueMS   [*si] = xMaxMS [*si];   // set up for max value
            searchNotDoneMS [*si] = true;

        }else if 	(m_searchIndex == 1 ){            
            // max value was tested
            x2MS [*si] = xForceValueMS [*si];
            y2MS [*si] = measuredY[*si];

            if 		    ( y1MS [*si] < y2MS [*si] ){  
                nextIMS         [*si] = 2 ;
                xForceValueMS   [*si] = x1MS [*si] + (x2MS [*si] - x1MS [*si]) * (1.0-notchStepfMS [*si] );
            }else{
                nextIMS         [*si] = 1 ;
                xForceValueMS   [*si] = x1MS [*si] + (x2MS [*si] - x1MS [*si]) * (    notchStepfMS [*si] );           
            }

        }else{ 
            // set up next search point           
            switch (nextIMS [*si]){
                case (1) : 
                    x1MS [*si] = xForceValueMS  [*si];      // save results
                    y1MS [*si] = measuredY      [*si];
                    break;
                case (2) : 
                    x2MS [*si] = xForceValueMS  [*si];      // save results
                    y2MS [*si] = measuredY      [*si];
                    break;
                default:
                    cout<<left<< setw(15)<<"MOO m_searchType";
                    searchNotDone   = false ;
                    break;
            }
            xRange = x2MS [*si] - x1MS [*si];
 
            if (xRange  >   notchMinStepMS [*si]){      
            
                if 		    ( y1MS [*si] < y2MS [*si] ){  
                    nextIMS         [*si] = 2 ;
                    xForceValueMS   [*si] = x1MS [*si] + (x2MS [*si] - x1MS [*si]) * (1.0-notchStepfMS [*si] );
                }else{
                    nextIMS         [*si] = 1 ;
                    xForceValueMS   [*si] = x1MS [*si] + (x2MS [*si] - x1MS [*si]) * (    notchStepfMS [*si] );           
                }
                
            }else{
                          //SEARCH IS DONE
                searchNotDoneMS [*si]   = false ; 						//  exit
                m_searchStepsMS [*si]   = m_searchIndex+1;
                yResultMS       [*si]   = measuredY[*si];
                //m_searchAlarmMS [*si]     = TARGET_FOUND;     // already set thus not needed
            }
 
         }
        // set overall search status
        if (searchNotDoneMS[*si])   searchNotDone = true;
    }
    m_searchIndex  	= m_searchIndex + 1;
    
}
void    SearchMod::KeySearchNext        (FloatM measuredY ){
//----------------------------------------------------------------------------------------
 
    searchNotDone   = false ;
    FloatM    lastX = xForceValueMS;

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        
        if (searchNotDoneMS [*si]){

           if ( MATH.Abs ( measuredY [*si] - yTargetMS [*si] )   >   yToleranceMS [*si]){

                // set next X value
                searchNotDoneMS [*si]   = true;
                xForceValueMS   [*si]   = xForceValueMS[*si] + yTargetMS[*si] - measuredY[*si];

                // guard against max, min            
                if       (xForceValueMS [*si] > xMaxMS [*si])  {
                    xForceValueMS   [*si]   = lastX     [*si];
                    searchNotDoneMS [*si]   = false ; 	    //search finished on this site
                    m_searchStepsMS [*si]   = m_searchIndex+1;
                    yResultMS       [*si]   = measuredY [*si];
                    m_searchAlarmMS [*si]   = MAX_FAILED;   
                }else if (xForceValueMS [*si] < xMinMS [*si])  {
                    xForceValueMS   [*si]   = lastX     [*si];
                    searchNotDoneMS [*si]   = false ; 	    //search finished on this site
                    m_searchStepsMS [*si]   = m_searchIndex+1;
                    yResultMS       [*si]   = measuredY [*si];
                    m_searchAlarmMS [*si]   = MIN_FAILED;   
               }
                
            } else {												                   
                //Target was found
                searchNotDoneMS [*si]   = false ; 	    //search finished on this site
                m_searchStepsMS [*si]   = m_searchIndex+1;
                yResultMS       [*si]   = measuredY [*si];
                m_searchAlarmMS [*si]   = TARGET_FOUND;   
            }
        }
        // set overall search status
        if (searchNotDoneMS [*si])   {searchNotDone = true;}
    }

    if(!searchNotDone){

//BoolS   aa ;
//aa = m_keyStart_map.find ( m_keyNumber ) != m_keyStart_map.end ( ) ;
//cout << "m_keyStart_map    " <<  aa  <<endl;


        BoolS   all_pass = true;
        for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
            if ( MATH.Abs ( yResultMS [*si] - yTargetMS [*si] )  >  yToleranceMS [*si]){ all_pass = false; }        
        }
//cout << "all_pass    " <<  all_pass  <<endl;

        if ( all_pass ){ 
            // search is done, save forceX value for next search
            if ( m_keyStart_map.find ( m_keyNumber ) != m_keyStart_map.end ( ) ){
                FloatM  nextX = m_keyStart_map [m_keyNumber];      
                for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
                    if ( MATH.Abs ( yResultMS [*si] - yTargetMS [*si] )   <=   yToleranceMS [*si]){
                        nextX [*si] = xForceValueMS[*si];  // adjust if passed
                    }        
                }        
                m_keyStart_map [m_keyNumber] = (m_keyStart_map [m_keyNumber]*(m_keyAvgN-1) + nextX)/m_keyAvgN;   //  average last m_keyAvgN values
            }else{
                // set first keyed X value if all sites pass
                m_keyStart_map [m_keyNumber] = xForceValueMS;   //  set initial start           
            }
        }
        
//aa = m_keyStart_map.find ( m_keyNumber ) != m_keyStart_map.end ( ) ;
//cout << "m_keyStart_map_end    " <<  aa  <<endl;
              
    }
    m_searchIndex  	+=  1; 
}










///////////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////////
BoolM   SearchMod::GetTargetFound       (){

//cout<<"m_searchAlarmMS "<<m_searchAlarmMS<<endl;

    BoolM   targetFound;
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        if ( m_searchAlarmMS [*si] > 0 ) {targetFound[*si] = false;}
        else                             {targetFound[*si] = true ;}
    }
    
    return (targetFound);
}







///////////////////////////////////////////////////////////////////////////////////////
// data blocks
void    SearchMod::StartDataBlock   (){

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

//    // add one blank line and 2nd for overlay data
//                      m_ssColIndxBuff<< endl;  // first  blank line
//    if (overlayData) {m_ssColIndxBuff<< endl;} // second blank line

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

void    SearchMod::AddCol           (StringS dataLabel, FloatS       dataValue, UnsignedS fieldWidth){

    m_ssDataBuff << right <<setw(fieldWidth) << dataValue << DSTR  ; // print value

    if (m_getHdr){   
        if (m_commentLine){
            m_ssColIndxBuff << left << "#";   // column number
            m_ssSiteBuff    << left << "#";   // site label 
            m_ssLabelBuff   << left << "#";   // data label 
        
            fieldWidth      = fieldWidth-1;
            m_commentLine   = false;
        }
            ++m_nColumns ;
       
            m_ssColIndxBuff << right <<setw(fieldWidth) << m_nColumns << DSTR;      // column number
            m_ssSiteBuff    << right <<setw(fieldWidth) << "all"      << DSTR;      // site label 
            m_ssLabelBuff   << right <<setw(fieldWidth) << dataLabel  << DSTR;      // data label 
    }  
 }
void    SearchMod::AddCol           (StringS dataLabel, FloatM       dataValue, UnsignedS fieldWidth){

        for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {

            if( std::count  (m_activeSiteVector.begin(), m_activeSiteVector.end(), si.GetValue()) ) {
                m_ssDataBuff << right <<setw(fieldWidth) << dataValue[*si]<< DSTR; // print value if active site
            }
            else{
                m_ssDataBuff << right <<setw(fieldWidth) << "nan"<< DSTR;     // print nan otherwise     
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
            
                fieldWidthL     = fieldWidth-1;
                m_commentLine   = false;
            }
            ++m_nColumns ;
            IntS    sI      = si.GetValue()  ; 
            StringS siStr   = "S" + sI.GetText(); 
       
            m_ssColIndxBuff << right <<setw(fieldWidthL) << m_nColumns<< DSTR;      // column number
            m_ssSiteBuff    << right <<setw(fieldWidthL) << siStr     << DSTR;      // site label 
            m_ssLabelBuff   << right <<setw(fieldWidthL) << dataLabel << DSTR;      // data label           
        }
    }
    
}


void    SearchMod::EndRow           (){
    if (m_getHdr){
        m_ssColIndxBuff << endl;       // column number
        m_ssSiteBuff    << endl;       // site label 
        m_ssLabelBuff   << endl;       // data label           
    }
    m_ssDataBuff << endl;              // print value

    m_getHdr = false; 
}


///////////////////////////////////////////////////////////////////////////////////////
void    SearchMod::SetSMPipeDebug       (BoolS      smPipeDebug ){
    m_smPipeDebug = smPipeDebug;
//    m_smPipeDebug = true; //TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT
}

void    SearchMod::WriteToSMPipe        (StringS    PipeString  ){

    // for debug
    if (m_smPipeDebug){cout << "SearchMod::WriteToSMPipe> " << PipeString ;}
    
    // send to gnuplot pipe
    fprintf (GNUPlotPipe, "%s", (const char *) PipeString );
//    fflush  (GNUPlotPipe);

}





void    SearchMod::SetPlotPath          (StringS    plotDirPath     ){

    // plotDirPath is the directory where to save gnuplot data
    if (plotDirPath.Length()==0){m_plotPath = "/tmp/";}
    else                        {m_plotPath = plotDirPath;}

    StringS     plotStr;        

    plotStr  = "cd '"+ m_plotPath + "' \n";   // cd to dir where the data is stored
    WriteToSMPipe         (plotStr);
    plotStr  = "\n";   // blank line
    WriteToSMPipe         (plotStr);

}

void    SearchMod::SetLineStyle         (StringS    lineStyle       ){
    m_lineStyle = lineStyle;  // "w l" , "w p", "w lp" 
}

void    SearchMod::SetPersistenceOn     (bool       persistenceOn   ){

    if (persistenceOn)  { m_persistenceOnLast = m_persistenceOn; m_persistenceOn     = persistenceOn; }
    else                { m_persistenceOnLast = false          ; m_persistenceOn     = persistenceOn; }
    
}
void    SearchMod::PlotTarget           (bool       plotTarget      ){
    m_plotTarget = plotTarget;
}


///////////////////////////////////////////////////////////////////////////////////////
void    SearchMod::DbgPrintSrchStep     (FloatM     measuredY ){
//----------------------------------------------------------------------------------------
    
    // DEBUG PRINT AND PLOT
    if ( (m_searchDebugMode & 1 ) ){  // save XY data for plot
        // save values for plots
        dbgXMSa.SetValue( m_searchIndex , xForceValueMS );  // save forced   X value for debug
        dbgYMSa.SetValue( m_searchIndex , measuredY     );  // save measured Y value for debug

        if(m_searchIndex==0){m_XcolI = m_nColumns;}  // save X col index
//m_XcolI.Print();
        AddCol          ("forcedX",     xForceValueMS);
        AddCol          ("measuredY",   measuredY);
        EndRow          ();
    }

    if (m_searchDebugMode & 2){     // PRINT DEBUG DATA if      m_searchDebugMode = x1x

        cout << dec << fixed << setprecision(3) << right;// set fixed floating mode, precision and right justify
        SiteIter    si; 
        
        if (searchDbgPrintHeader){
        
            // create header string
            StringS     sStr="----";    // for "Step"
            StringS     sSite; for (int i = 0; i<FW; ++i){sSite += "-"; }  // one site "-----------"
           
            for (si = ActiveSites.Begin(); !si.End(); ++si){ sStr += sSite+sSite;  }                 
            if (m_searchType != SEARCH_NOTCH_MS){               
                for (si = ActiveSites.Begin(); !si.End(); ++si){ sStr += sSite;   }     // skip error column            
            }
            m_headerSize = sStr.Length();

            sStr +="--------------------";    // for "search type and tnum"
            
            // print header        
            cout<<sStr<<endl;  // "------------" line
            cout<<"Step";

            for (si = ActiveSites.Begin(); !si.End(); ++si){cout<<right <<setw(FW-1)<<"srcX_S"<<IntS( *si );}
            for (si = ActiveSites.Begin(); !si.End(); ++si){cout<<right <<setw(FW-1)<<"msrY_S"<<IntS( *si );}               
            if (m_searchType != SEARCH_NOTCH_MS){               
                for (si = ActiveSites.Begin(); !si.End(); ++si){cout<<right <<setw(FW-1)<<"errY_S"<<IntS( *si );}
            }
            cout<<" "<<m_searchTypeStr << setw(6) << m_tnum;
            cout<<endl;
            cout<<sStr<<endl;  // "------------" line

            searchDbgPrintHeader = false;        
        }

        // print search data
        cout<<setw(4)   <<  m_searchIndex << setprecision(PRECISION);                
        for (si = ActiveSites.Begin(); !si.End(); ++si){cout<<right <<setw(FW)<<xForceValueMS   [*si];}     // print X value
        for (si = ActiveSites.Begin(); !si.End(); ++si){cout<<right <<setw(FW)<<measuredY       [*si];}     // print Y value
        if (m_searchType != SEARCH_NOTCH_MS){               
            for (si = ActiveSites.Begin(); !si.End(); ++si){cout<<right <<setw(FW)<<yTargetMS   [*si] - measuredY    [*si];}   // print target-Y                               
        }                 
        for (si = ActiveSites.Begin(); !si.End(); ++si){cout<<right <<setw( 2)<<searchNotDoneMS [*si];}     // print search done
        cout<<endl;
          
        cout<<setprecision(3);   // back to normal for now            
    
    }             
    
}
void    SearchMod::DbgPrintSrchResult   (){
//----------------------------------------------------------------------------------
    if (!searchNotDone){    

        StringM alarmStr;
        BoolS   noAlarms(true);
        
        SiteIter    si; 
        for (si = ActiveSites.Begin(); !si.End(); ++si){
            UnsignedS   alarmV =  m_searchAlarmMS [*si];            
            switch (alarmV){ 
                 case (TARGET_FOUND):         alarmStr[*si] = "noAlarm";     break;
                 case (MIN_AND_MAX_PASSED):   alarmStr[*si] = "minMaxPassed";break;
                 case (MIN_AND_MAX_FAILED):   alarmStr[*si] = "minMaxFailed";break;
                 case (TARGET_NOT_FOUND):     alarmStr[*si] = "notFound";    break;
                 case (SLOPE_FAILED):         alarmStr[*si] = "slopeFailed"; break;
                 case (MIN_FAILED):           alarmStr[*si] = "minFailed";   break;
                 case (MAX_FAILED):           alarmStr[*si] = "maxFailed";   break;
                 default:   cout<<__func__<<" MOO m_searchAlarmMS error"<<endl;break;
           }
           if (alarmV>0) { noAlarms = false; }
        }
            
        if (m_searchDebugMode &2 ){    
        
    //        m_headerSize
            StringS     sStr;
            for (int i = 0; i<m_headerSize; ++i){sStr += "="; }
                    
            cout    << sStr;
            if  (noAlarms)   {cout << endl;}    
            else             {cout << " alarms:  " << alarmStr          << endl;}

        }
        if (m_searchDebugMode &8 ){
        
            // print number of search steps and alarms
            cout    << setw(6) << m_tnum << " "
                    << m_searchTypeStr+"_TotalSearchSteps: " <<setw(4) << m_searchIndex 
                    << "    eachSite: "<<setw(4) << m_searchStepsMS;
                
            if  (noAlarms)   {cout << endl;}    
            else             {cout << "    alarms:  " << alarmStr          << endl;}

        }

        if (m_searchDebugMode &4 ){
            // print search result at end of search
      
             // create header string   
            StringS     sStr ; for (int i = 0; i<HW1; ++i){ sStr  += "="; }  // for line name
            StringS     sSite; for (int i = 0; i<FW1; ++i){ sSite += "="; }  // one site "-----------"
            for (si = ActiveSites.Begin(); !si.End(); ++si){ sStr += sSite;  }                 
            // print header        
            cout << dec << fixed << setprecision(3) << right;// set fixed floating mode, precision and right justify
            cout<<sStr<<endl;  // "------------" line
            
            // print search type        
            cout<<left <<setw(HW1)<<m_searchTypeStr; 
            for (si = ActiveSites.Begin(); !si.End(); ++si){cout<<right <<setw(FW1-1)<<"S"<<IntS( *si );}
            cout<<endl; 

            // print search result        
            cout<<left <<setw(HW1)<<" From            "; for (si = ActiveSites.Begin(); !si.End(); ++si){cout<<right<<setw(FW1)<<xMinMS          [*si];} cout<<endl; 
            cout<<left <<setw(HW1)<<" To              "; for (si = ActiveSites.Begin(); !si.End(); ++si){cout<<right<<setw(FW1)<<xMaxMS          [*si];} cout<<endl; 
            cout<<left <<setw(HW1)<<" Target          "; for (si = ActiveSites.Begin(); !si.End(); ++si){cout<<right<<setw(FW1)<<yTargetMS       [*si];} cout<<endl; 
            cout<<left <<setw(HW1)<<" Tolerance       "; for (si = ActiveSites.Begin(); !si.End(); ++si){cout<<right<<setw(FW1)<<yToleranceMS    [*si];} cout<<endl; 
            cout<<left <<setw(HW1)<<"  FinalX         "; for (si = ActiveSites.Begin(); !si.End(); ++si){cout<<right<<setw(FW1)<<xForceValueMS   [*si];} cout<<endl; 
            cout<<left <<setw(HW1)<<"  FinalY         "; for (si = ActiveSites.Begin(); !si.End(); ++si){cout<<right<<setw(FW1)<<yResultMS       [*si];} cout<<endl; 
            cout<<left <<setw(HW1)<<"  TargetError    "; for (si = ActiveSites.Begin(); !si.End(); ++si){cout<<right<<setw(FW1)<<yTargetMS       [*si] -yResultMS[*si];} cout<<endl; 
            cout<<left <<setw(HW1)<<" searchNotDoneMS "; for (si = ActiveSites.Begin(); !si.End(); ++si){cout<<right<<setw(FW1)<<searchNotDoneMS [*si];} cout<<endl; 
            cout<<left <<setw(HW1)<<" searchAlarmMS   "; for (si = ActiveSites.Begin(); !si.End(); ++si){cout<<right<<setw(FW1)<<alarmStr        [*si];} cout<<endl; 

            if ( m_keyStart_map.find ( m_keyNumber ) != m_keyStart_map.end ( ) ){
                FloatM startV = m_keyStart_map [ m_keyNumber ];
                cout<<left <<setw(HW1)<<" nextStartV      "; for (si = ActiveSites.Begin(); !si.End(); ++si){cout<<right<<setw(FW1)<<startV          [*si];} cout<<endl; 
            } 

            cout<<sStr<<endl;  // "------------" line
        }
    }
}

void    SearchMod::SaveData             (StringS filePathName , FloatM1D xMSa, FloatM1D yMSa ){

//    cout << "saving file    " << filePath  << " ... ";


    // print block table to cout
    if (m_coutFileData){
//    if (1){
        cout << m_ssColIndxBuff.str();  
        cout << m_ssSiteBuff.str();  
        cout << m_ssLabelBuff.str();  
        cout << m_ssDataBuff.str();  
    } 

//
    std::vector<IntS> activeSiteVector;
    for (SiteIter si = ActiveSites.Begin() ; !si.End(); ++si){
        IntS siteNum = IntS(si.GetValue());
        activeSiteVector.push_back(siteNum); 
    }

    FloatM  xms;
    FloatM  yms;


    // write or append current data to plotFile
    //----------------------------------------------------    
    ofstream    plotFile;

    if(m_persistenceOnLast)    { plotFile.open (filePathName , ios::app ); }  // append to data file
    else                       { plotFile.open (filePathName );            }  // write  to data file

if(0){    
    if(plotFile){
    
        UnsignedS   aSize       = xMSa.GetSize();
        BoolS       printHdr    = true;

        plotFile << fixed << setprecision(3) << right;  //set fixed floating mode, precision and right justify  

        for (UnsignedS lineI = 0; lineI<aSize; ++lineI){
            if(printHdr){
                plotFile   
                    <<right<<setw(FW)<< "# xData"<<DSTR    
                    <<right<<setw(FW)<< "yData"  <<DSTR   
                << endl;
                printHdr = false;   
            }
            
//                plotFile 
//                    <<right<<setw(FW)<< xMSa   [lineI]    
//                    <<right<<setw(FW)<< yMSa   [lineI]    
//                << endl;

                xms = xMSa   [lineI];
                yms = yMSa   [lineI];
                
                // print x values
                for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si){

                    IntS siteNum = IntS(si.GetValue());           
                    if( std::count  (activeSiteVector.begin(), activeSiteVector.end(), siteNum) )
                        plotFile << right <<setw(FW) << xms[*si]<<DSTR;
                    else
                        plotFile << right <<setw(FW) << "nan"<<DSTR;                     
                }
                
                // print y values
                for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si){

                    IntS siteNum = IntS(si.GetValue());           
                    if( std::count  (activeSiteVector.begin(), activeSiteVector.end(), siteNum) )
                        plotFile << right <<setw(FW) << yms[*si]<<DSTR;
                    else
                        plotFile << right <<setw(FW) << "nan"<<DSTR;                     
                }                              
                plotFile <<endl;
        }       
        plotFile << endl; // add separator       
        plotFile.close();
//        cout << " DONE " <<endl; 
    }else{
        cout << " !!! could not open " << filePathName << " file for write !!!" << endl;  
    } //plotFile


}
   if(plotFile){
            // print block table to file
            plotFile << m_ssColIndxBuff.str();  
            plotFile << m_ssSiteBuff.str();  
            plotFile << m_ssLabelBuff.str();  
            plotFile << m_ssDataBuff.str();  

            plotFile << endl; // add separator       
            plotFile << endl; // add separator    ?????????????   
            plotFile.close();

    }else{
        cout << " !!! could not open " << filePathName << " file for write !!!" << endl;  
    } //plotFile

    StartDataBlock      ();  // init for next run
    


    // write current data to plotFileLast 
    //----------------------------------------------------        
    if(m_persistenceOn){
    
        ofstream    plotFile (filePathName + "Last");
       
        if(plotFile){
        
            UnsignedS   aSize       = xMSa.GetSize();
            BoolS       printHdr    = true;

            plotFile << fixed << setprecision(3) << right;  //set fixed floating mode, precision and right justify  

            for (UnsignedS lineI = 0; lineI<aSize; ++lineI){
                if(printHdr){
                    plotFile   
                        <<right<<setw(FW)<< "# xData" <<DSTR   
                        <<right<<setw(FW)<< "yData"   <<DSTR 
                    << endl;
                    printHdr = false;   
                }
//                    plotFile 
//                        <<right<<setw(FW)<< xMSa   [lineI]    
//                        <<right<<setw(FW)<< yMSa   [lineI]    
//                    << endl;

                    xms = xMSa   [lineI];
                    yms = yMSa   [lineI];
                    
                    // print x values
                    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si){

                        IntS siteNum = IntS(si.GetValue());           
                        if( std::count  (activeSiteVector.begin(), activeSiteVector.end(), siteNum) )
                            plotFile << right <<setw(FW) << xms[*si] <<DSTR;
                        else
                            plotFile << right <<setw(FW) << "nan"    <<DSTR;                     
                    }
                    
                    // print y values
                    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si){

                        IntS siteNum = IntS(si.GetValue());           
                        if( std::count  (activeSiteVector.begin(), activeSiteVector.end(), siteNum) )
                            plotFile << right <<setw(FW) << yms[*si] <<DSTR;
                        else
                            plotFile << right <<setw(FW) << "nan"    <<DSTR;                     
                    }
                                   
                    plotFile <<endl;
            }
            
            plotFile.close();

        }else{
            cout << " !!! could not open " << filePathName + "Last" << " file for write !!!" << endl;  
        } //plotFile
         
    } //m_persistence


    // write last found value to plotFileLastV 
    //----------------------------------------------------        
    if(m_persistenceOn){
    
        ofstream    plotFile ;
        if(m_persistenceOnLast)    { plotFile.open (filePathName  + "LastV", ios::app ); }  // append to data file
        else                       { plotFile.open (filePathName  + "LastV");            }  // write  to data file
      
        if(plotFile){
        
            plotFile << fixed << setprecision(3) << right;  //set fixed floating mode, precision and right justify  

//            BoolS       printHdr    = true;
//            if(printHdr){
//                plotFile   
//                    <<right<<setw(FW)<< "# xData" <<DSTR   
//                    <<right<<setw(FW)<< "yData"   <<DSTR 
//                << endl;
//                printHdr = false;   
//            }

            UnsignedS   aSize       = xMSa.GetSize();
            xms = xMSa   [aSize-1];
            yms = yMSa   [aSize-1];
            
            // print x values
            for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si){

                IntS siteNum = IntS(si.GetValue());           
                if( std::count  (activeSiteVector.begin(), activeSiteVector.end(), siteNum) )
                    plotFile << right <<setw(FW) << xms[*si] <<DSTR;
                else
                    plotFile << right <<setw(FW) << "nan"    <<DSTR;                     
            }
            
            // print y values
            for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si){

                IntS siteNum = IntS(si.GetValue());           
                if( std::count  (activeSiteVector.begin(), activeSiteVector.end(), siteNum) )
                    plotFile << right <<setw(FW) << yms[*si] <<DSTR;
                else
                    plotFile << right <<setw(FW) << "nan"    <<DSTR;                     
            }
                           
            plotFile <<endl;        
            plotFile.close();

        }else{
            cout << " !!! could not open " << filePathName + "Last" << " file for write !!!" << endl;  
        } //plotFile
         
    } //m_persistence

    m_persistenceOnLast = m_persistenceOn; // set persistance for next run  

}

void    SearchMod::DeleteSearchDataFiles(){

    if(remove (m_plotPath + m_plotFileName)         != 0) {cout<< "error deleting file '"<<m_plotPath + m_plotFileName          <<"'"<<endl;}
    if(remove (m_plotPath + m_plotFileName+"Last")  != 0) {cout<< "error deleting file '"<<m_plotPath + m_plotFileName+"Last"   <<"'"<<endl;}
    if(remove (m_plotPath + m_plotFileName+"LastV") != 0) {cout<< "error deleting file '"<<m_plotPath + m_plotFileName+"LastV"  <<"'"<<endl;}

}
   

void    SearchMod::DbgPlotEnd           (FloatM xMS, FloatM yMS, FloatM1D &xMSa, FloatM1D &yMSa, FloatM1D &xyMSa){

    //set search pointer array
    ptr_xy_MSa.SetValue( 0 , xMS );
    ptr_xy_MSa.SetValue( 1 , yMS );
    
    UnsignedS   aSize = xMSa.GetSize();

    if (aSize>m_searchIndex){
        for (int ii = m_searchIndex; ii<int(aSize) ; ++ii){
//            cout<< m_searchIndex << "\t" << ii<<endl;

            xMSa.SetValue( ii , xMS );
            yMSa.SetValue( ii , yMS );      
        }     
    }

    
    // create xy plot array
    VP.Pick ( xMSa , 0 , 1 , xyMSa , 0, 2, aSize );
    VP.Pick ( yMSa , 0 , 1 , xyMSa , 1, 2, aSize );

    TIME.Wait(0.);  // trap here and add xMSa or yMSa or xyMSa plot to sd

    // save search for gnuplot
    SaveData( m_plotPath + m_plotFileName   , xMSa.Slice(0,m_searchIndex) , yMSa.Slice(0,m_searchIndex) );


    //----------------------------------------------------
    // create GnuPlot command
    //----------------------------------------------------

    StringS     plotStr;        

    plotStr  = "clear ;    \n";
    plotStr += "         set grid ; \n";    
    plotStr += "         set title  \"" + m_searchTypeStr + "\"; \n";   
    plotStr += "         set xlabel \"ForcedValue\" ; \n";   
    plotStr += "         set ylabel \"MeasuredValue\" \n";   
    WriteToSMPipe         (plotStr);


//-----------------------------------------
//g(x)=a
//plot a=1,g(x) w p  lc a pt 1 , \
//     a=2,g(x) w p  lc a pt 1 , \
//     a=3,g(x) w p  lc a pt 1 , \
//     a=4,g(x) w p  lc a pt 6 


//    //----------------------------------------------------
//    // try gnuplot features do not delete
//    //----------------------------------------------------
//    IntS    tI = 0;
//    IntS    loopN = 3;
//    FloatS  fracColor = 0;
//    IntS    rgbColor  = 0;
//
//    plotStr = ""; // clear plot command
//    plotStr += "g(x)=a; a=-4 \n " ;
//    plotStr += "plot [0:10] [] a  w l  lc 1 \\\n";
//
//    for (IntS loopI = 0; loopI<=loopN; loopI++) {
//
//        fracColor   = 1.*loopI/loopN;
//        rgbColor    = loopI;
//
//        plotStr += " , \"<echo ' 1 " + loopI.GetText() + "'\"   notitle  w p   lc " + loopI.GetText() + " pt 6  ps 3";
//        plotStr += "  \\\n";    //   \ and new line
//
//        plotStr += " , \"<echo ' 2 " + loopI.GetText() + "'\"   notitle  w p   lc palette frac " + fracColor.GetText()  + " pt 7  ps 3";
//        plotStr += "  \\\n";    //   \ and new line
//
//        plotStr += " , \"<echo ' 3 " + loopI.GetText() + "'\"   notitle  w p   lc 1   pt " + loopI.GetText() + " ps 3";
//        plotStr += "  \\\n";    //   \ and new line
//
//        plotStr += " , \"<echo ' 4 " + loopI.GetText() + "'\"   notitle  w p   lc 1   pt 6   ps " + loopI.GetText() ;
//        plotStr += "  \\\n";    //   \ and new line
//
////        plotStr += " , \"<echo ' 5 " + loopI.GetText() + "'\"   notitle  w p   lc rgb #00000" + rgbColor.GetText()  + " pt 7  ps 3";
////        plotStr += "  \\\n";    //   \ and new line
//
//    }
//    plotStr += "\n\n";
//    WriteToSMPipe         (plotStr);  // send to gnuplot
//
//    fflush  (GNUPlotPipe);
//   
//    plotStr = ""; // clear plot command
//    
//    
//return; //TTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTTT


    //----------------------------------------------------
    // plot search data
    //----------------------------------------------------
    int     nLoadedSites    = LoadedSites.GetNumSites();
    int     nActiveSites    = ActiveSites.GetNumSites();

    IntS    sI;
    IntS    xI;
    IntS    yI;
//    IntS    nSites      = nActiveSites;
    IntS    nSites      = nLoadedSites;
    BoolS   firstSite   = true;
//    xI      = 0 ;                 // init x data column
    xI      = int(m_XcolI) ;        // init x data column

    plotStr = "";    // clear plot command
//    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
    for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
    
        sI = IntS(si.GetValue()); // get integer value of site
        ++xI ;                    // x data column              //xI++
        yI = xI + nSites;         // y data column

        if (firstSite){plotStr += "plot  \"" + m_plotFileName + "\" " ; firstSite = false;}  //set file name
        else          {plotStr += "                  , \"\"              " ;}               //use the same file  
              
        plotStr += " u " + xI.GetText() + ":" + yI.GetText() ;  // " u <siteN X>:<siteN Y> "

        if(m_persistenceOn)    {
            plotStr += " notitle         "; // no title,

//            plotStr += " w l    lt " + sI.GetText() + " lw 1 ";         // w l  lt<siteN> lw 1
//          plotStr += " w lp   lt " + sI.GetText() + " lw 1 ";         // w lp lt<siteN> lw 1
//          plotStr += " w lp  lt " + sI.GetText() + " pt 6 ps 1 ";     // w lp lt<siteN> pt 6 ps 1

            if (m_lineStyle=="w l"){ plotStr += "w l  lc " + sI.GetText()               ;}   // set  " w l  lc Sn        "
            else                   { plotStr += "w p  lc " + sI.GetText() + " pt 1 ps 2";}   // set  " w p  lc Sn   pt 1 "


            plotStr += " \\\n";    // \ and new line
        }else{
            plotStr += " title \"Site" + sI.GetText() + " \" ";          // set title " title "SiteXX "
            if (m_lineStyle=="w l"){ plotStr += "w l  lc " + sI.GetText()               ;}   // set  " w l  lc Sn        "
            else                   { plotStr += "w p  lc " + sI.GetText() + " pt 1 ps 2";}   // set  " w p  lc Sn   pt 1 "
            
            plotStr += " \\\n";    // \ and new line
        }
    }



    //-----------------------------------------------------------
    // mark last data point
    //-----------------------------------------------------------
    // , "<echo '-38.8939 -508.515'"   notitle  w p   lc 1 pt 6  ps 3 \

    xI          = 0 ;                 // init x data column
    firstSite   = true;
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        sI = IntS(si.GetValue()); // get integer value of site

        FloatS xFinal = xMS    [*si];
        FloatS yFinal = yMS    [*si];  
// cout<<" xFinal           "<<xFinal<<endl;
// cout<<" xFinal.GetText() "<<xFinal.GetText()<<endl;  
// !!! how to print the value with 3 digits past decimal point?        
                //   , "<echo 'xFinal yFinal'"   notitle  w p   lc SI pt 6  ps 3 
        plotStr += "         , \"<echo '" + xFinal.GetText() +" "+ yFinal.GetText() + "'\"   notitle  w p   lc " + sI.GetText() + " pt 13  ps 2";
        plotStr += " \\\n";    //   \ and new line


//cout<<" plotStr "<<plotStr<<endl;


    }




if(1){        //TTTTTTTTTTTTTTTTT
    //-----------------------------------------------------------
    // add current data with points if m_persistenceOn
    //-----------------------------------------------------------
    if(m_persistenceOn)    {
        xI          = 0 ;                 // init x data column
        firstSite   = true;
//        for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
        
            sI = IntS(si.GetValue()); // get integer value of site
            ++xI ;                    // x data column
            yI = xI + nSites;         // y data column

            if (firstSite){plotStr += "         , \""  + m_plotFileName + "Last"+"\"" ;firstSite = false;} //set file name               
            else          {plotStr += "         , \"\" " ;}                                                    //use the same file

            plotStr += " u " + xI.GetText() + ":" + yI.GetText() ;  // " u <siteN X>:<siteN Y> "
            plotStr += " title \"site " + sI.GetText() + " \" ";
 //           plotStr += m_lineStyle + " lt " + sI.GetText() + " lw 2 ";
            plotStr += " w p lt " + sI.GetText() + " lw 2 ";
            plotStr += " \\\n";    //   \ and new line
        }
    } //m_persistenceOn
}

    //-----------------------------------------------------------
    // add last data point if m_persistenceOn
    //-----------------------------------------------------------
    if(m_persistenceOn)    {
        xI          = 0 ;                 // init x data column
        firstSite   = true;
//        for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        for (SiteIter si = LoadedSites.Begin(); !si.End(); ++si) {
        
            sI = IntS(si.GetValue()); // get integer value of site
            ++xI ;                    // x data column
            yI = xI + nSites;         // y data column

            if (firstSite){plotStr += "         , \""  + m_plotFileName + "LastV"+"\"" ;firstSite = false;} //set file name               
            else          {plotStr += "         , \"\" " ;}                                                 //use the same file

            plotStr += " u " + xI.GetText() + ":" + yI.GetText() ;  // " u <siteN X>:<siteN Y> "
//            plotStr += " title \"site " + sI.GetText() + " \" ";
            plotStr += " notitle ";
            
 //           plotStr += m_lineStyle + " lt " + sI.GetText() + " lw 2 ";
//            plotStr += " w p lt " + sI.GetText() + " lw 2 ";
//            plotStr += " w p  lt " + sI.GetText() + " pt 6 ps 3 ";     // w lp lt<siteN> pt 6 ps 1
//            plotStr += " w p   pt 6 ps 3 ";     // w lp lt<siteN> pt 6 ps 1
            plotStr += " w p  lc " + sI.GetText() + " pt 6 ps 3 ";     // w lp lt<siteN> pt 6 ps 1


            plotStr += " \\\n";    //   \ and new line
        }
    } //m_persistenceOn









    //-----------------------------------------------------------
    // add target
    //-----------------------------------------------------------
    if(m_plotTarget){
        SiteIter si = ActiveSites.Begin();
        
        FloatS ll;
        FloatS ul;

        switch (m_searchType){
            case (SEARCH_BIN_MS):
                ll = yTargetMS[*si] - yToleranceMS[*si];
                plotStr += "         , ";
                plotStr += " ll(x) =  " + ll.GetText() + " , ";
                plotStr += " ll(x) title \"Target\"  w l   lc 1 lw 1   " ;
                plotStr += " \\\n";    //   \ and new line
                break;
            default:
                ll = yTargetMS[*si] - yToleranceMS[*si];
                ul = yTargetMS[*si] + yToleranceMS[*si];
                plotStr += "         ,";
                plotStr += " ll(x) =  " + ll.GetText() + " ,";
                plotStr += " ul(x) =  " + ul.GetText() + "  \\\n";
                plotStr += "         , ll(x) title   \"Target\"  w l   lc 1 lw 1  \\\n" ;
                plotStr += "         , ul(x) notitle           w l   lc 1 lw 1  \\\n" ;
 //               plotStr += " \\\n";    //   \ and new line
                break;
        }

    }



    //-----------------------------------------------------------

    plotStr += "\n\n";
    WriteToSMPipe         (plotStr);  // send to gnuplot

    fflush  (GNUPlotPipe);




    TIME.Wait(0.);  // trap here and see gnuplot

}

void    SearchMod::StartGnuPlot         (){
//------------------------------------------------------------------------------------------------

    //-------------------------------------
    // start gnuplot
    //-------------------------------------
            StringS     spPlotTitle = "SearchMod";    
            StringS     gnuPlotPath ;    
            StringS     plotStr;        
//    static  BoolS       startGplot = true; 


//    if (opendir ("/opt/RFTOOLS") != NULL){gnuPlotPath = "/opt/RFTOOLS/bin/gnuplot";}
//    if (opendir ("/u/rftools"  ) != NULL){gnuPlotPath = "/u/rftools/bin/gnuplot";}
//    else                                 {gnuPlotPath = "/usr/bin/gnuplot        ";}

// in centos 6.2 use
gnuPlotPath = "/usr/bin/gnuplot";


    if (m_startGplot){
//        GNUPlotPipe = popen(gnuPlotPath + " -background white \n" , "w" );       
        GNUPlotPipe = popen(gnuPlotPath + " -background white   > /dev/null 2>&1  \n" , "w" );   // no messages    
   //("gnuplot -xrm 'gnuplot*background: black \n");

////      plotStr  = "set terminal wxt  \n";
//        plotStr  = "set terminal X11 title \"SearchMod\"  position 950,450 noraise \n";
//        WriteToSMPipe         (plotStr);


        plotStr  = "set terminal X11 ";
        plotStr += "title \"" + spPlotTitle + "\" ";
        plotStr += "size 600,400 ";   
        plotStr += "position 950,450 noraise \n";
        WriteToSMPipe      (plotStr);       

        plotStr  = "cd '"+ m_plotPath + "' \n";   // cd to dir where the data is stored
        WriteToSMPipe         (plotStr);

        plotStr  = "\n";   // blank line
        WriteToSMPipe         (plotStr);
        m_startGplot = false; 
    }



}
 
void    SearchMod::StopGNUPlot          (){
//-------------------------------------------------------------------------------

//    if (DebugLevel){  // set with SetDebugLevel(1);
//        cout << "StopGNUPlot SearchMod"<< " "<<GNUPlotPipe<<endl;
//    }
    fflush  (GNUPlotPipe);
    fclose  (GNUPlotPipe);  // close gnuplot
    
    return;
}

void    SearchMod::ResizeDebugArrays    (unsigned maxSteps ){

//    m_searchMaxIndex = maxSteps-1;
    
    dbgErrMSa.Resize( maxSteps  , SV_CONTENT_LOSE); 
    dbgXMSa.Resize  ( maxSteps  , SV_CONTENT_LOSE);  
    dbgYMSa.Resize  ( maxSteps  , SV_CONTENT_LOSE); 
    dbgXYMSa.Resize ( maxSteps*2, SV_CONTENT_LOSE); 
}

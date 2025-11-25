//*****************************************************************************
//
//
//_____________________________________________________________________________
//

#include <string>
#include <iostream>
#include <sstream>

#define NEW_DC_SPE_CONTROLLER

#include "DisplayInterface.h"


/********************************************************************
 */
using namespace std;
using namespace CSC::Diag;

/*-----------------------------------------------------------------------------
 *
 */
DisplayInterface*
DisplayInterface::getNewDisplayInterface ( CTaskBase* pCtaskBase )
{
    if ( 0 != pCtaskBase ) return new DcDisplay ( pCtaskBase );
    else return new TerminalDisplay ( );
}


/*-----------------------------------------------------------------------------
 *
 */
void
DcDisplay::traceMessage ( std::stringstream& traceStream, 
			  int                traceLevel, 
			  int                flags)
{
    m_pCtaskBase->Trace( traceStream, traceLevel, flags ); 
    traceStream.clear();
    traceStream.str("");
}

/*-----------------------------------------------------------------------------
 *
 */
teDcState 
DcDisplay::reportMeasurementResultToSpeCtrler ( bool testPassed )
{
    int returnVal = m_pCtaskBase->
	ReportMsrmntResult( testPassed ? keTR_PASSED : keTR_FAILED );
		
    return  static_cast<teDcState>(returnVal);
}

/*-----------------------------------------------------------------------------
 *
 */
bool
DcDisplay::shouldTestBeHalted ( ) 
{ 
    return m_pCtaskBase->CheckState( ) == keCMD_STOP;
}

/*-----------------------------------------------------------------------------
 *
 */
bool 
DcDisplay::getDiagParameter( const std::string& parameterName, 
			     std::string&       paramValue )
{
    paramValue.clear ( );
    return m_pCtaskBase->GetStringParameter( parameterName.c_str( ) , 
					     paramValue);
}

/*-----------------------------------------------------------------------------
 *
 */
void
TerminalDisplay::traceMessage ( const char* msg, 
				int         thisTraceLevel, 
				int         flags )
{
    int thisIntTraceLevel = -1;

    switch ( thisTraceLevel ) {
    case keDCTRACE_NONE     : thisIntTraceLevel = 0; break;
    case keDCTRACE_TERSE    : thisIntTraceLevel = 0; break;
    case keDCTRACE_MODERATE : thisIntTraceLevel = 0; break;
    case keDCTRACE_EXPANDED : thisIntTraceLevel = 0; break;
    case keDCTRACE_VERBOSE  : thisIntTraceLevel = 0; break;
    case keDCTRACE_ALL      : thisIntTraceLevel = 20; break;
    default                 : thisIntTraceLevel = 20; break;
    }

    if (  thisIntTraceLevel >= m_traceLevel ) {
	std::cout << "thisIntTraceLevel " << thisIntTraceLevel <<
	    " TraceLevel " << m_traceLevel << " " << msg;
    }
}

/*-----------------------------------------------------------------------------
 *
 */
void
TerminalDisplay::traceMessage ( std::stringstream& traceStream, 
				int                traceLevel, 
				int                flags)
{
    traceMessage ( traceStream.str( ).c_str( ), traceLevel, flags );
    traceStream.clear();
    traceStream.str("");
}

/*-----------------------------------------------------------------------------
 *
 */
void
TerminalDisplay::LogMessage ( const char* msg,  
			      int         logLevel, 
			      int         flags )
{
    switch ( logLevel ) {
    case keDCLOG_NONE: break;
    case keDCLOG_PASS: std::cout << msg ; break;
    case keDCLOG_FAIL: std::cout << msg ; break;
    case keDCLOG_ALL:  std::cout << msg ; break;
    }
}

/*-----------------------------------------------------------------------------
 *
 */
void
TerminalDisplay::LogMessage ( std::stringstream& logStream, 
			      int                logLevel, 
			      int                flags )
{
    LogMessage ( logStream.str().c_str(), logLevel, flags );
    logStream.clear();
    logStream.str("");
}


/*-----------------------------------------------------------------------------
 *
 */
teDcState
TerminalDisplay::reportMeasurementResultToSpeCtrler ( bool testPassed )
{
    return keCMD_CONTINUE;
}

/*-----------------------------------------------------------------------------
 *
 */
bool
TerminalDisplay::getDiagParameter(const std::string& parameterName, 
				  std::string&       paramValue)
{
    paramValue.clear ();
    return false;
}

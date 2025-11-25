#pragma once
//
//**************************************************************
//
//  Workfile:   DisplayInterface.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2005
//
//--------------------------------------------------------------
//

#if !defined ( __DISPLAY_INTERFACE_H__ )
#define __DISPLAY_INTERFACE_H__

//-----------------------------------------------------------------------------
//

#include <string>
#include <iostream>
#include <sstream>

#include "dcTaskBase.h"

//-----------------------------------------------------------------------------
//

class CTaskBase;

namespace CSC {
    namespace Diag {

	//-----------------------------------------------------------------------------
	//
	class DisplayInterface {
	public: 

	    static DisplayInterface* getNewDisplayInterface ( CTaskBase* pCtaskBase );

	    virtual unsigned int GetCurrentTraceFilter ( ) = 0;

	    virtual void traceMessage ( const char* msg, 
					int         traceLevel, 
					int         flags = 0 ) = 0;

	    virtual void traceMessage ( std::stringstream& traceStream, 
					int                traceLevel, 
					int                flags = 0 ) = 0;

	    virtual void LogMessage ( const char* msg,  
				      int         logLevel = keDCLOG_ALL, 
				      int         flags = 0 ) = 0;

	    virtual void LogMessage ( std::stringstream& logStream, 
				      int                 logLevel = keDCLOG_ALL, 
				      int                 flags = 0 ) = 0;

	    virtual bool WillResultBeDisplayed ( int cResult ) = 0;
 
	    virtual teDcState reportMeasurementResultToSpeCtrler ( bool testPassed ) = 0;

	    // true if test is to be stopped else false
	    virtual bool shouldTestBeHalted ( ) = 0;

	    virtual bool getDiagParameter( const std::string& parameterName, 
					   std::string&       paramValue ) = 0;
            virtual ~DisplayInterface() {}

	};


	//-----------------------------------------------------------------------------
	//
	class DcDisplay : public DisplayInterface {
	public: 
	    DcDisplay ( CTaskBase* pCtaskBase ) : m_pCtaskBase ( pCtaskBase ) {
	    }

	    unsigned int GetCurrentTraceFilter ( ) {
		return m_pCtaskBase->GetCurrentTraceFilter ( );
	    }

	    void traceMessage ( const char* msg, 
				int         traceLevel, 
				int         flags = 0 ) {
		m_pCtaskBase->Trace( msg, traceLevel, flags ); 
	    }

	    void traceMessage( std::stringstream& traceStream, 
			       int                traceLevel, 
			       int                flags = 0 );

	    void LogMessage ( const char* msg,  
			      int         logLevel = keDCLOG_ALL, 
			      int         flags = 0 ) {
		m_pCtaskBase->LogMessage( msg, logLevel, flags ); 
	    }

	    void LogMessage ( std::stringstream& logStream, 
			      int                logLevel = keDCLOG_ALL, 
			      int                flags = 0 ) {
		m_pCtaskBase->LogMessage( logStream, logLevel, flags );
	    }

	    bool WillResultBeDisplayed ( int cResult ) {
          // SPR 127635:  Only the low-level dcTrace() or dcLogMessage()
          // function should make the "will be displayed" decision.
		return ( true );
	    }

	    teDcState reportMeasurementResultToSpeCtrler ( bool testPassed );

	    bool shouldTestBeHalted ( );

	    bool getDiagParameter( const std::string& parameterName, 
				   std::string&       paramValue );

	private:
	    CTaskBase* m_pCtaskBase;
	};

	class TerminalDisplay  : public DisplayInterface {
	public: 
	    TerminalDisplay ( ) { m_traceLevel = 3; }

	    unsigned int GetCurrentTraceFilter ( ) {
		return m_traceLevel;
	    }

	    void traceMessage ( const char* msg, 
				int         traceLevel, 
				int         flags = 0 );

	    void traceMessage( std::stringstream& traceStream, 
			       int                traceLevel, 
			       int                flags = 0);

	    void LogMessage ( const char* msg,  
			      int         logLevel = keDCLOG_ALL, 
			      int         flags = 0 );

	    void LogMessage ( std::stringstream& logStream, 
			      int                logLevel = keDCLOG_ALL, 
			      int                flags = 0 );
    
	    bool WillResultBeDisplayed ( int cResult ) {
		return true;
	    }

	    bool shouldTestBeHalted ( ) { return false; }

	    teDcState reportMeasurementResultToSpeCtrler ( bool testPassed );

	    bool getDiagParameter( const std::string& parameterName, 
				   std::string&       paramValue );

	private:
	    int m_traceLevel;
	};

    } //   namespace Diag
} // namespace CSC {

#endif // __DISPLAY_INTERFACE_H__

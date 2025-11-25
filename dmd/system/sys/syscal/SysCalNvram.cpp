//
//-----------------------------------------------------------------------------
//
//
//
//
//-----------------------------------------------------------------------------
//
#include "CSCDirect.h"

#include "SysCalNvram.h"

//-----------------------------------------------------------------------------
//
extern CSCDirect* cscDirect;

//-----------------------------------------------------------------------------
//
SysCalNvram::SysCalNvram ( const std::string signalName )
    : m_signalName ( signalName )
{
    assert ( m_signalName.size( ) != 0 );
    
    m_acCalPerSignalInterface = cscDirect->AcCal( )->Signal ( m_signalName );

    //    test ( );
}

//-----------------------------------------------------------------------------
//
SysCalNvram::~SysCalNvram ( )
{

}

//-----------------------------------------------------------------------------
//
void
SysCalNvram::setCalibrationDate ( const time_t& date )
{
    m_acCalPerSignalInterface->setCalibrationDate ( date );
}

//-----------------------------------------------------------------------------
//
void
SysCalNvram::getCalibrationDate ( time_t& date )
{
    m_acCalPerSignalInterface->getCalibrationDate ( date );
}

//-----------------------------------------------------------------------------
//
void
SysCalNvram::setCalibratedState ( bool  calibratedState )
{
    m_acCalPerSignalInterface->setCalibratedState ( calibratedState );
}

//-----------------------------------------------------------------------------
//
void
SysCalNvram::getCalibratedState ( bool&  calibratedState )
{
    m_acCalPerSignalInterface->getCalibratedState ( calibratedState );
}

//------------------------------------------------------------------------------
//
//
//
void 
SysCalNvram::setAcCalRevLevel ( unsigned int majorNumber,
				unsigned int minorNumber)
{
    m_acCalPerSignalInterface->setAcCalRevLevel ( majorNumber, minorNumber );
}


//------------------------------------------------------------------------------
//
//
//
void 
SysCalNvram::getAcCalRevLevel ( unsigned int& majorNumber,
				unsigned int& minorNumber )
{
    unsigned int acCalRevLevel;

    m_acCalPerSignalInterface->getAcCalRevLevel ( majorNumber, minorNumber );
}

//-------------------------------------------------------------------
//
void
SysCalNvram::setAcCalVenusType ( unsigned int venusType )
{
    m_acCalPerSignalInterface->setAcCalVenusType ( venusType );
}

//-------------------------------------------------------------------
//
void
SysCalNvram::getAcCalVenusType ( unsigned int& venusType )
{
    m_acCalPerSignalInterface->getAcCalVenusType ( venusType );
}

//-------------------------------------------------------------------
//
void
SysCalNvram::setAcCalTimeScale ( double timeScale )
{
    m_acCalPerSignalInterface->setAcCalTimeScale ( timeScale );
}

//-------------------------------------------------------------------
//
void
SysCalNvram::getAcCalTimeScale ( double& timeScale )
{
    m_acCalPerSignalInterface->getAcCalTimeScale ( timeScale );
}


//-----------------------------------------------------------------------------
//
void
SysCalNvram::setOneTgEdgeTypeCalibrationData ( const std::string&                              tgEdgeTypeName,
					       const std::vector< std::vector<unsigned int> >& acCal)
{
    m_acCalPerSignalInterface->setCalibrationData ( tgEdgeTypeName, acCal );
}

//-----------------------------------------------------------------------------
//
void
SysCalNvram::getOneTgEdgeTypeCalibrationData ( const std::string&                        tgEdgeTypeName,
					       std::vector< std::vector<unsigned int> >& acCal)
{
    m_acCalPerSignalInterface->getCalibrationData ( tgEdgeTypeName, acCal );
}

//-----------------------------------------------------------------------------
//
void
SysCalNvram::saveCalibrationData ( )
{
    m_acCalPerSignalInterface->saveCalibrationData ( );
}

//-----------------------------------------------------------------------------
//
void
SysCalNvram::setAcCalTypeLegacyCommonNode  ( )
{
    m_acCalPerSignalInterface->setAcCalTypeLegacyCommonNode  ( );
}

//-----------------------------------------------------------------------------
//
void
SysCalNvram::test ( )
{
    unsigned int module = 0xFFFF;
    unsigned int slot   = 0xFFFF;

    m_acCalPerSignalInterface->getSelectedInstrument ( module, slot );

    std::vector< std::vector<unsigned int> > acCal ( 96 );
    
    for ( int chnl = 0 ; chnl < 96 ; ++chnl ) {
	acCal[ chnl ].resize ( 4 );
	for ( int tg = 0 ; tg < 4; ++tg ) {
	    acCal[ chnl ][ tg ] = ( chnl * 100 + tg );
	}
    }

    setOneTgEdgeTypeCalibrationData ( "DrvH", acCal );
}

const std::string&
SysCalNvram::getAcCalSerialNum()
{
    m_acCalPerSignalInterface->getAcCalSerialNum();
}    

//
//------------------------------------------------------------------------------
//
//
//
//
//------------------------------------------------------------------------------
//

#include <map>
#include <string>

#include <sstream>                      // ostream
#include <iosfwd>                       // stream classes
#include <iostream>                     // stream classes
#include <iomanip>                      // stream manipulators
#include <time.h>
#include <fstream>                      // ofstream, ifsream
#include <vector>
#include "TgEdgeNameToEnumMap.h"
#include "system/include/common/XMLSerializer.h"

//------------------------------------------------------------------------------
//

TgEdgeNameToEnumMap::FmtLogicCalValueTypeEnumToEdgeNameMap TgEdgeNameToEnumMap::s_fmtLogicEnumToEdgeNameMap;

TgEdgeNameToEnumMap::EdgeNameToFmtLogicCalValueTypeEnumMap TgEdgeNameToEnumMap::s_edgeNameToFmtLogicCalValueTypeEnumMap;

TgEdgeNameToEnumMap::AcCalNvmEnumToEdgeNameMap             TgEdgeNameToEnumMap::s_acCalNvmEnumToEdgeNameMap;

TgEdgeNameToEnumMap::EdgeNameToAcCalNvmEnumMap             TgEdgeNameToEnumMap::s_edgeNameToAcCalNvmEnumMap;

TgEdgeNameToEnumMap*                                       TgEdgeNameToEnumMap::s_tgEdgeNameToEnumMap = 0;

//------------------------------------------------------------------------------
//
const TgEdgeNameToEnumMap*
TgEdgeNameToEnumMap::getInstance ( )
{
    if ( 0 == s_tgEdgeNameToEnumMap ) {
	s_tgEdgeNameToEnumMap = new ( TgEdgeNameToEnumMap );
    }

    return s_tgEdgeNameToEnumMap;
}

//------------------------------------------------------------------------------
//
TgEdgeNameToEnumMap::TgEdgeNameToEnumMap ( )
{
    createCalValueTypeNameEnumMap ( );
    createEtAcCalEnumToEdgeMap ( );
}

//------------------------------------------------------------------------------
//
const std::string&
TgEdgeNameToEnumMap::getTgEdgeName ( CSCSDPIN96Nvm::ENvmDataTag edgeNameEnum ) const
{
    if ( s_acCalNvmEnumToEdgeNameMap.find ( edgeNameEnum ) == s_acCalNvmEnumToEdgeNameMap.end ( ) ) {
	assert ( 0 );
	edgeNameEnum = CSCSDPIN96Nvm::et_AcCal_NA;
    }

    return s_acCalNvmEnumToEdgeNameMap[ edgeNameEnum ];
}

//------------------------------------------------------------------------------
//
const std::string&
TgEdgeNameToEnumMap::getTgEdgeName ( CSCFormatLogic::CalValueType edgeNameEnum ) const
{
    if ( s_fmtLogicEnumToEdgeNameMap.find ( edgeNameEnum ) == s_fmtLogicEnumToEdgeNameMap.end ( ) ) {
	assert ( 0 );
	edgeNameEnum = CSCFormatLogic::CSCFormatLogic::C_NA;
    }

    return s_fmtLogicEnumToEdgeNameMap[ edgeNameEnum ];
}

//------------------------------------------------------------------------------
//
CSCSDPIN96Nvm::ENvmDataTag 
TgEdgeNameToEnumMap::getNvmEnum ( const std::string& edgeName ) const
{
    if ( s_edgeNameToAcCalNvmEnumMap.find ( edgeName ) == s_edgeNameToAcCalNvmEnumMap.end ( ) ) {
	assert ( 0 );
	return CSCSDPIN96Nvm::et_AcCal_NA;
    }

    return s_edgeNameToAcCalNvmEnumMap[ edgeName ];
}


//------------------------------------------------------------------------------
//
void 
TgEdgeNameToEnumMap::createCalValueTypeNameEnumMap ( )
{
    if ( s_fmtLogicEnumToEdgeNameMap.size ( ) != 0 ) return;

    s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_DL ]    = "DrvL";
    s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_DH ]    = "DrvH";
    s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_DL_DH ] = "DrvHL";
    s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_DZ ]    = "DrvHiz";

    s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_EL ]    = "StrbL";
    s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_EL_ET ] = "StrbLZ";
    s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_EL_EV ] = "StrbLV";

    s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_EH ]    = "StrbH";
    s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_EH_ET ] = "StrbHZ";
    s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_EH_EV ] = "StrbHV";

    s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_EV ]    = "StrbV";
    s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_ET ]    = "StrbZ";

    s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_OW ]    = "OpenW";

    s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_NA ]    = "Na";     

    assert ( CSCFormatLogic::C_NA + 1 == s_fmtLogicEnumToEdgeNameMap.size ( ) );

    FmtLogicCalValueTypeEnumToEdgeNameMap::iterator itor = s_fmtLogicEnumToEdgeNameMap.begin ( );

    for ( ; itor != s_fmtLogicEnumToEdgeNameMap.end ( ); ++itor ) {
	s_edgeNameToFmtLogicCalValueTypeEnumMap[ itor->second ] = itor->first;
    }
}

void 
TgEdgeNameToEnumMap::createEtAcCalEnumToEdgeMap ( )
{
    if ( s_acCalNvmEnumToEdgeNameMap.size ( ) != 0 ) return;
    assert ( s_fmtLogicEnumToEdgeNameMap.size ( ) != 0 );

    s_acCalNvmEnumToEdgeNameMap[ CSCSDPIN96Nvm::et_AcCal_DL ]   = s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_DL ];	      	  
    s_acCalNvmEnumToEdgeNameMap[ CSCSDPIN96Nvm::et_AcCal_DH ]   = s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_DH ];	      	  
    s_acCalNvmEnumToEdgeNameMap[ CSCSDPIN96Nvm::et_AcCal_DHL ]    = s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_DL_DH ];	      	  
    s_acCalNvmEnumToEdgeNameMap[ CSCSDPIN96Nvm::et_AcCal_DHIZ ]   = s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_DZ ];	      	  

    s_acCalNvmEnumToEdgeNameMap[ CSCSDPIN96Nvm::et_AcCal_CL ]   = s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_EL ];	      	  
    s_acCalNvmEnumToEdgeNameMap[ CSCSDPIN96Nvm::et_AcCal_StrbLZ ] = s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_EL_ET ];	      	  
    s_acCalNvmEnumToEdgeNameMap[ CSCSDPIN96Nvm::et_AcCal_StrbLV ] = s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_EL_EV ];	      	  

    s_acCalNvmEnumToEdgeNameMap[ CSCSDPIN96Nvm::et_AcCal_CH ]   = s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_EH ];	      	  
    s_acCalNvmEnumToEdgeNameMap[ CSCSDPIN96Nvm::et_AcCal_StrbHZ]  = s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_EH_ET ];	      	  
    s_acCalNvmEnumToEdgeNameMap[ CSCSDPIN96Nvm::et_AcCal_StrbHV ] = s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_EH_EV ];	      	  

    s_acCalNvmEnumToEdgeNameMap[ CSCSDPIN96Nvm::et_AcCal_StrbV ]  = s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_EV ];	      	  
    s_acCalNvmEnumToEdgeNameMap[ CSCSDPIN96Nvm::et_AcCal_StrbZ ]  = s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_ET ];

    s_acCalNvmEnumToEdgeNameMap[ CSCSDPIN96Nvm::et_AcCal_OPENW ]     = s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_OW ];	      	  

    s_acCalNvmEnumToEdgeNameMap[ CSCSDPIN96Nvm::et_AcCal_NA ]     = s_fmtLogicEnumToEdgeNameMap[ CSCFormatLogic::C_NA ];	      	  

    assert ( s_acCalNvmEnumToEdgeNameMap.size ( ) == s_fmtLogicEnumToEdgeNameMap.size ( ) );

    AcCalNvmEnumToEdgeNameMap::iterator itor = s_acCalNvmEnumToEdgeNameMap.begin ( );

    for ( ; itor != s_acCalNvmEnumToEdgeNameMap.end ( ); ++itor ) {
	s_edgeNameToAcCalNvmEnumMap[ itor->second ] = itor->first;
    }
}

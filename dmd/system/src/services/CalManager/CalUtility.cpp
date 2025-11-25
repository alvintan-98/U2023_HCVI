
// to get the directory of a user
#include <pwd.h>


#include "CalUtility.h"
#include <vector>
#include <iterator>
#include <iomanip>
#include <sstream>



/**************************************************************
 *
 *
 */
bool 
CSC::DMD::CalManager::isNumericString ( const std::string& str ) 
{
    //             0      1       2        3          4               5
    enum state { eStart, eSign, eInteger, eDecimalNumber, eExponentStart, eExponent };

    //   std::cout << std::endl << str << std::endl;

    int state = 0;

    for ( std::string::const_iterator itor = str.begin ( ); itor != str.end ( ); ++itor ) {
	//	std::cout << state << " " << *itor;
	if ( isdigit( *itor ) ) {
	    switch ( state ) {
	    case eStart         : state = eInteger;  break;
	    case eSign          : state = eInteger;  break;
	    case eInteger       : state = eInteger;  break;
	    case eDecimalNumber : state = eDecimalNumber;  break;
	    case eExponentStart : state = eExponent; break;
	    case eExponent      : state = eExponent; break;
	    default:
		return false;
	    }
	}
	else if ( *itor == '.' ) {
	    switch ( state ) {
	    case eStart    : state = eDecimalNumber; break;
	    case eInteger  : state = eDecimalNumber;  break;
	    default:
		return false;
	    }
	}
	else if ( *itor == 'e' || *itor == 'E' ) {
	    switch ( state ) {
	    case eInteger      : state = eExponentStart; break;
	    case eDecimalNumber: state = eExponentStart; break;
	    default:
		return false;
	    }
	}
	else if ( *itor == '+' || *itor == '-' ) {
	    switch ( state ) {
	    case eStart        : state = eSign; break;
	    case eExponentStart: state = eExponent; break;
	    default:
		return false;
	    }
	}
	else {
	    //	    std::cout << state << " " << *itor << " RETURN " << std::endl;;
	    return false;
	}
	//	std::cout << "  " << state << " " << *itor << std::endl;
    }
    
    //    std::cout << state << " " << std::endl;
    return ( eInteger == state )  || ( eDecimalNumber == state ) || ( eExponent  == state ) ;
}

/**************************************************************
 *
 *
 */
void 
CSC::DMD::CalManager::getUsrHomeDir ( const std::string& usrName, 
				      std::string& usrHomePath )
{
    usrHomePath.clear ( );

	struct passwd pw, *pswdStruct;
	char buf[4096];
	int iRet;

    while (true) 
	{
		iRet = getpwent_r(&pw, buf, 4096, &pswdStruct);
		if (iRet)
			break;
		std::string  pswdName( pswdStruct->pw_name );
		if ( usrName == pswdName ) {
			usrHomePath = pswdStruct->pw_dir;
			break;
		}
    }

    endpwent ( );
}

bool
CSC::DMD::CalManager::timeScaleToDouble ( const std::string strTimeScale, 
					  double&           timeScale )
{
    bool validTimeScale = true;

    if ( strTimeScale == "sec" )  timeScale = 1;
    else if ( strTimeScale == "msec" ) timeScale = 1e-3;
    else if ( strTimeScale == "usec" ) timeScale = 1e-6;
    else if ( strTimeScale == "nsec" ) timeScale = 1e-9;
    else if ( strTimeScale == "psec" ) timeScale = 1e-12;
    else validTimeScale = false;

    return validTimeScale;
}

bool
CSC::DMD::CalManager::resistanceScaleToDouble ( const std::string strResistanceScale, 
						double&           resistanceScale )
{
    bool validResistranceScale = true;

    if ( strResistanceScale == "ohm" )       resistanceScale = 1;
    else if ( strResistanceScale == "mohm" ) resistanceScale = 1e-3;
    else if ( strResistanceScale == "kohm" ) resistanceScale = 1e3;
    else validResistranceScale = false;

    return validResistranceScale;
}


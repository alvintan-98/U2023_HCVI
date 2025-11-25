#include <iomanip>

#include <math.h>

#include "CSCFormatNumber.h"

using namespace std;
using namespace CSC;
#include <string>
#include <sstream>

bool CSCFormatNumber::m_formatValue = true;

/**************************************************************
*
*
*/
CSCFormatNumber::CSCFormatNumber ( double value, const std::string& unit, int precision ) 
    : m_frmtdValue ( unit )
{
    valToString ( value, m_frmtdValue, precision );
}

/**************************************************************
*
*
*/
std::string& 
CSCFormatNumber::valToString( double value, std::string& strValue, int precision )
{
    const char* prefix[ ]  = { " ", " m", " u", " n", " p",
			       " ", " K", " M", "" };
    int index = 8;

    if ( m_formatValue && (fabs (value) < 1.0 )) {
	for ( index = 0; index < 4 && fabs ( value ) < 1.0; index++ ) {
	    value *= 1000;
	    precision -= 3;
	}
    } else if ( m_formatValue ) {
	for ( index = 5; index < 7 && fabs ( value ) > 1000; index++ ) {
	    value /= 1000;
	}
    }

    if ( 0 >= precision ) precision = 1;

    std::string unit =  prefix[ index ] + strValue;
    std::ostringstream  strStream;

    //    strStream.setf(ios::fixed);
    strStream << fixed << setprecision ( precision ) << showpoint << value 
		<< (m_formatValue ? unit : "" );

    strValue = strStream.str ( );

    return strValue;
}

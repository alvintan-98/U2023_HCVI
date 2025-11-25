#include <cstring>
#include <cassert>

#include "CSCDpsDiagUtility.h"
#include <map>
#include "DiagCommonValues.h"

using namespace std;
using namespace CSC::Diag;

/**************************************************************
*
*
*/
DpsDiagStringUtil theOnlyDpsDiagStringUtil;

const std::string DpsDiagStringUtil::emtyString;

/**************************************************************
*
*
*/
void DpsDiagStringUtil::enumerateRange ( const std::vector<std::string>& vecOfStrings,
				std::vector<int>& numbers )
{
    if ( vecOfStrings.size ( ) == 0 ) return;


    for ( size_t i = 0 ; i < vecOfStrings.size ( ); i++ ) {
	char c = vecOfStrings [ i ][ 0 ];
	if ( ',' == c ) continue;
	if ( isdigit ( c ) == false ) continue;

	std::string current(vecOfStrings [ i ]);
	int start, end;
	end = start = atoi ( current.c_str( ) );
	if ( ( i + 2 < vecOfStrings.size( ) )
	     && ( vecOfStrings[ i + 1 ] == ":" || vecOfStrings[ i + 1 ] == "-" )
	     ) {
	    end = atoi ( vecOfStrings[ i + 2 ].c_str ( ) );
	    i += 2;
	}

	if ( start > end ) {
	    for ( ; start >= end; --start ) {
		numbers.push_back ( start );
	    }
	} else {
	    for ( ;start <= end; ++start ) {
		numbers.push_back ( start );
	    }
	}
    }
}

/**************************************************************
 *
 *
 */
size_t DpsDiagStringUtil::indexOf ( const std::string& mainString,
			   const std::string&	delms )
{
    const size_t notFound = std::basic_string<char>::npos;
    size_t index = notFound;

    size_t aIndex = 0;
    aIndex = mainString.find_first_of ( delms );

    for ( size_t i = 0 ; i < delms.size ( ); ++i ) {
	size_t tmpIndex = mainString.find ( delms[ i ] );
	if ( tmpIndex != notFound ) {
	    if ( index == notFound || tmpIndex < index ) {
		index = tmpIndex;
	    }
	}
    }

    assert ( aIndex == index );

    return index;
}

/**************************************************************
 *
 *
 */
void DpsDiagStringUtil::splitString ( const std::string& inputString,
			     std::vector<std::string>& vecOfStrings ,
			     std::string delms )
{
    const size_t notFound = std::basic_string<char>::npos;

    std::string tmp ( inputString );
    size_t index;

    char c[2];
    c[ 1 ] = 0;
    while ( true ) {
	index = indexOf ( tmp, delms );
	if ( notFound == index ) break;

	c[ 0 ] = tmp[ index ];
	std::string d( c );
	if ( index == 0 && c[ 0 ] != ' ' ) {
	    vecOfStrings.push_back( d );
	} else if ( index > 0 ) {
	    std::string subString = tmp.substr( 0, index );
	    vecOfStrings.push_back ( subString );
	    if ( c[ 0 ] != ' ' ) {
		vecOfStrings.push_back( d );
	    }
	}
	tmp.erase ( 0, index + 1 );
    }

    if ( tmp.size ( ) > 0 ) vecOfStrings.push_back ( tmp );
}

/**************************************************************
 *
 *
 */
void DpsDiagStringUtil::expandUsersChoice ( const std::string& userResponse,
					    std::vector<int>& channels )
{
    std::vector<std::string> vecOfStrings;
    std::vector<int> vecOfint;
    splitString ( userResponse, vecOfStrings, " ,-:" );
    enumerateRange( vecOfStrings, channels );
}


/**************************************************************
 *
 *
 */
void DpsDiagStringUtil::getUserInput ( const std::string& msg,
				       std::string& userResponse,
				       const std::string& defaultValue )
{
    userResponse = defaultValue;

    char buf[200];
    buf [ 0 ] = '\0';
    std::cout << msg << " " <<  std::flush;
    std::cin.getline ( buf, sizeof ( buf ) );
    if ( strlen ( buf ) > 0 ) userResponse = std::string(buf);
}


/**************************************************************
 *
 *
 */
namespace CSC {
  namespace Diag {

    static int xx = 0 ;
    bool isKeyBoardHit ( double secTimeOut,
			 bool display)
    {
      timeval timeOut;
      timeOut.tv_sec = static_cast<int>(secTimeOut);
      timeOut.tv_usec = static_cast<int>(secTimeOut * 1e6);

      if ( display && xx <= 1 ) {
	cout << endl << "timeOut.tv_sec " << timeOut.tv_sec << " timeOut.tv_usec " << timeOut.tv_usec << endl;
	xx++;
      }

      fd_set readFds;
      FD_ZERO ( &readFds );
      FD_SET ( 0, &readFds);
      bool keyHit = select(1, &readFds, NULL, NULL, &timeOut) != 0 ;

      return keyHit;
    }

  } //namespace Diag
} // namespace CSC


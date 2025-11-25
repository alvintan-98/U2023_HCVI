//
//**************************************************************
//
//  $Workfile:   CSCDpsDiagUtility.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Author:
//
//  Description:

//--------------------------------------------------------------
#ifndef __CSCSDPS_DIAG_UTILITY_H__
#define __CSCSDPS_DIAG_UTILITY_H__

#include <iostream>
#include <sstream>
#include <vector>

namespace CSC {
    namespace Diag {

	bool isKeyBoardHit ( double secTimeOut,
			     bool display = false);

	template<typename  dataType>
	    inline void initVec (std::vector<dataType>& vec, int count,
				 dataType initValue, bool clear = true ) {

	    if ( clear ) vec.clear ( );

	    vec.insert ( vec.end ( ), count, initValue );
	}

	template<typename  T1, typename T2>
	    inline void copyVec ( typename std::vector<T2>::iterator srcItorBegin,
				  typename std::vector<T2>::iterator srcItorEnd,
				  std::vector<T1>& dest,
				  bool clear = true ) {
	    if ( clear ) dest.clear ( );
	    dest.insert ( dest.end (), srcItorBegin, srcItorEnd );
	}

	class DpsDiagStringUtil {
	public:
	    static void enumerateRange ( const std::vector<std::string>& vecOfStrings,
					 std::vector<int>& numbers );

	    static size_t indexOf ( const std::string& mainString,
				    const std::string& delms );

	    static void splitString ( const std::string& inputString,
				      std::vector<std::string>& vecOfStrings ,
				      std::string delms = " ");

	    static void expandUsersChoice ( const std::string& userResponse,
					    std::vector<int>& channels );

	    static const std::string& toUpper ( const std::string& str );

	    template<typename T>
		static void getUserInput ( const std::string& prompt,
					   T& userChoice,
					   const T& defaultValue = T( ))
		{
		    userChoice = defaultValue;

		    std::cout << prompt << " " ;
		    std::cout.flush ( );

		    std::string str;
		    getline(std::cin, str);
		    std::istringstream sStream ( str );

		    sStream >> userChoice;
		}

	    static const std::string emtyString;

#if !defined( EVAL_BRD )
	    static void getUserInput ( const std::string& msg,
				       std::string& userResponse,
				       const std::string& defaultValue = emtyString );
#endif // EVAL_BRD


	    static bool isHex ( const std::string& str ) {
		return ( str.size ( ) > 2 && ( str[0] == '0' && ( str[1] == 'x' || str[1] == 'X' ) ) );
	    }

	    template<typename T>
		void vectorOfStringToTvector ( const std::vector<std::string>& vecOfString,
					       std::vector<T>& tVector )
		{
		    std::vector<std::string>::const_iterator strItor = vecOfString.begin ( );
		    for (  ; strItor != vecOfString.end ( ) ; ++strItor ) {
			std::istringstream iStream( *strItor );
			T val;
			if ( isHex ( *strItor ) ) {
			    iStream >> std::hex >> val;
			} else {
			    iStream >> val;
			}
			tVector.push_back ( val );
		    }
		}

	};

	template<typename T1>
	    class Divider {
	    public:

	    Divider(T1 divider) : m_divider( divider) {}

	    template< typename T2 >
		void operator() ( T2& value ) {
		value /= m_divider;
	    }

	    private:
	    Divider( );
	    private:
	    T1 m_divider;
	};


    } // name space Diag
} // namespace CSC



#endif // __CSCDIAG_TEST_PARAMS_H__

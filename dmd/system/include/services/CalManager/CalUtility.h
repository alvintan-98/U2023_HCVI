
#ifndef __CAL_UTILITY_H__
#define __CAL_UTILITY_H__

#include <iostream>

#include <map>
#include <algorithm>


namespace CSC {
    namespace DMD {
	namespace CalManager {
	    
	    template < typename T_FIRST, typename T_SECOND >
		class DisplayApair { 
		public:
		DisplayApair ( std::ostream& oStream = std::cout ) : m_oStream (  oStream ) { }

		void operator( ) ( const std::pair<T_FIRST, T_SECOND>& aPair ) {
		    m_oStream << "\t\t" << aPair.first << " " << aPair.second <<  std::endl;
		}
		
		private:
		std::ostream& m_oStream;
	    };

	    template < typename T_KEY, typename T_VALUE>
		void displayMap ( std::ostream& oStream/* = std::cout*/,
				  std::map<T_KEY , T_VALUE>& maP ) {

		std::for_each ( maP.begin( ), maP.end ( ), DisplayApair<T_KEY, T_VALUE> ( oStream ) );
 	    } 

	    template < typename T >
		void stringToNumericValue ( const std::string& strValue,
					    T& value ) {
		std::stringstream strStream ( strValue );
		strStream >> value ;
	    }


	    bool isNumericString ( const std::string& str );

	    void getUsrHomeDir ( const std::string& usrName, std::string& usrHomePath );

	    bool timeScaleToDouble ( const std::string strTimeScale, 
							  double&           timeScale );

	    bool resistanceScaleToDouble ( const std::string strResistanceScale, 
					   double&           resistanceScale );
	} // CalManager
    } // DMD
} // CSC


#endif // __CAL_UTILITY_H__

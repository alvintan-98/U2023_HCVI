#ifndef __INTER_MODULE_CAL_CONTAINER_H__
#define __INTER_MODULE_CAL_CONTAINER_H__

#include <iostream>
#include <vector>

namespace CSC {
    namespace DMD {
	namespace CalManager {

	    //----------------------------------------------------------------------------
	    //
	    class AmoduleCalContainer;
	    typedef std::vector<AmoduleCalContainer* > ModulesCalList;

	    //----------------------------------------------------------------------------
	    //
	    class AmoduleCalContainer {

	    public:
	    
		AmoduleCalContainer ( int moduleNumber, double calValue );

		int moduleNumber ( ) const { return m_moduleNumber ; } 

		void setCalValue ( double _calValue ) { m_calValue = _calValue; }

		double calValue ( ) const { return m_calValue ; } 

		void displayCal ( std::ostream& oStream,
				  double        calValueTimeScale ) const;

	    private:
		AmoduleCalContainer ( );

	    private:

		int      m_moduleNumber;

		double   m_calValue;
	    };

	    ///-------------------------------------------------------------------
	    //
	    
	    class InterModuleCalContainer {
	    public:
		InterModuleCalContainer ( );

		~InterModuleCalContainer( );

		void setCalValueTimeScale ( double calValueTimeScale );

		const AmoduleCalContainer*
		    getModuleCalContainer ( int moduleNumber ) const;

		bool hasModule ( int moduleNumber );

		void addOneModuleCal ( int moduleNumber,
				       double calValue );

		double calValue ( int moduleNumber ) const;
	    
		void getAllModuleNumbers ( std::vector<int>& moduleNumbers ) const;

		void displayCal (  std::ostream& oStream,
				   bool scaled = true ) const;

	    private:


	    private:

		// the cal value is stored in the file
		// in milli, nano, peco etc seconds
		// this variable will be used to normalize the cal to seconds
		double                       m_calValueTimeScale;

		ModulesCalList               m_modulesCalList;
		
	    };

	} // namespace CalManager
    } // namespace DMD
} // namespace CSC

#endif // __INTER_MODULE_CAL_CONTAINER_H__



    

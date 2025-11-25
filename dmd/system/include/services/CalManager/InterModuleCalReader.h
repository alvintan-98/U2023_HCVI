
#ifndef __INTER_MODULE_CAL_READER_H__
#define __INTER_MODULE_CAL_READER_H__


#include <vector>
#include <memory>

namespace CSC {
    namespace DMD {
	namespace CalManager {

	    class InterModuleCalReader  {
	    public:
		virtual ~InterModuleCalReader ( ) { }
		
		static InterModuleCalReader* getFileReader ( );

		virtual void runTest ( ) = 0;

		virtual void display( std::ostream& oStream, bool scaled ) = 0 ;

		virtual void readCalFile (  ) = 0;

		virtual double getCalValue ( int moduleNumber ) const = 0;

		virtual void getAllModuleNumbers ( std::vector<int>& moduleNumbers ) const = 0;
	    };

	    typedef const std::unique_ptr<CSC::DMD::CalManager::InterModuleCalReader> AutoInterModuleCalReader;

	} // CalManager
    } // DMD
} // CSC


#endif // __INTER_MODULE_CAL_READER_H__

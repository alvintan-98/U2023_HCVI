#ifndef __OMNI_EVENT_TYPES_H__
#define __OMNI_EVENT_TYPES_H__

#include <iostream>
#include <map>
#include <vector>
#include <string>

#include "VenusType.h"

namespace CSC {
    namespace DMD {
	namespace CalManager {


		enum OmniTgEventCatagory { eUnknown, etgEvtDrive, etgEvtStrobe, etgNotUsed };

		/*--------------------------------------------------
		 */
		class OmniTgEventTypes {
		    
		public:
		    static OmniTgEventTypes* OmniTgEventTypesInstance ( );

		    OmniTgEventTypes ( ) { }

		    virtual ~OmniTgEventTypes ( ) { }
    
		    virtual OmniTgEventCatagory eventCatagory  ( CSC::DMD::teVenusType venusType,
								 const std::string& eventName ) = 0;

		    virtual double defaultCalValue ( CSC::DMD::teVenusType venusType,
						     const std::string& eventName ) = 0;

		    virtual double defaultCalValue (  CSC::DMD::teVenusType venusType,
						      OmniTgEventCatagory   eventCatagory ) = 0;

		private:

		    OmniTgEventTypes ( const OmniTgEventTypes& );

		};

	} // CalManager
    } // DMD
} // CSC


#endif // __OMNI_EVENT_TYPES_H__

    
    

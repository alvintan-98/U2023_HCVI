#ifndef __OMNI_EVENT_TYPES_IMP_H__
#define __OMNI_EVENT_TYPES_IMP_H__

#include <iostream>
#include <map>
#include <vector>
#include <string>

#include "OmniTgEventTypes.h"

namespace CSC {
    namespace DMD {
	namespace CalManager {

		class OneEventType;
		typedef std::map<std::string, OneEventType*> EventTypeList;
		typedef std::map<CSC::DMD::teVenusType, EventTypeList*> VenusEventTypesList;

		/*--------------------------------------------------
		 */
		class OneEventType {
		public:
		    OneEventType ( const std::string&  name, 
				   CSC::DMD::CalManager::OmniTgEventCatagory catagory,
				   double              defaultValue );

		    const std::string name ( ) { return m_name; }

		    OmniTgEventCatagory catagory ( ) { return m_catagory; }

		    double defaultValue ( ) { return m_defaultValue; }

		
		private:
		    OneEventType ( );
		    OneEventType ( const OneEventType& );
		    OneEventType& operator= ( const OneEventType& );

		private:
		    std::string         m_name;
		    OmniTgEventCatagory m_catagory;
		    double              m_defaultValue;
		};

		/*--------------------------------------------------
		 */
		class OmniTgEventTypesImp : public OmniTgEventTypes {

		public:
		    static OmniTgEventTypesImp* OmniTgEventTypesImpInstance ( );

		    virtual ~OmniTgEventTypesImp ( );
    
		    OmniTgEventCatagory eventCatagory  ( CSC::DMD::teVenusType venusType,
							 const std::string& eventName );

		    void getAllTgEventTypeNames ( CSC::DMD::teVenusType venusType,
							 std::vector<std::string>& eventName );

		    void getTheVenusTypes ( std::vector<CSC::DMD::teVenusType>& venusTypes );

		    void addOneEvent ( CSC::DMD::teVenusType  venusType,
					      const std::string&     eventName,
					      const std::string&     catagory,
					      double                 defaultValue );
				   
		    double defaultCalValue ( CSC::DMD::teVenusType venusType,
					     const std::string&    eventName );

		    double defaultCalValue (  CSC::DMD::teVenusType venusType,
					      OmniTgEventCatagory   eventCatagory );


		private:

		    OmniTgEventTypesImp ( );

		    OmniTgEventTypesImp ( const OmniTgEventTypesImp& );

		    void init ( );

		    static void deleteInstance ( );

		    EventTypeList& aVenusEventTypesList ( CSC::DMD::teVenusType venusType );

		private:
		    // the cal value is stored in the file
		    // in milli, nano, peco etc seconds
		    // this variable will be used to normalize the cal to seconds
		    double                m_calValueTimeScale;

		    VenusEventTypesList   m_venusEventTypes;

		    static OmniTgEventTypesImp*  m_omniTgEventTypesImp;
		};

	} // CalManager
    } // DMD
} // CSC


#endif // __OMNI_EVENT_TYPES_IMP_H__

    
    

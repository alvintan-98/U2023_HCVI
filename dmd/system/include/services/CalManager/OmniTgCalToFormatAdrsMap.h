#ifndef __OMNI_TG_CAL_TO_FORMAT_ADRS_MAP_H__
#define __OMNI_TG_CAL_TO_FORMAT_ADRS_MAP_H__

#include <iostream>
#include <map>


namespace CSC {
    namespace DMD {
	namespace CalManager {

		typedef std::map<int, std::string> TgCalToTgFormatAdrsMap;

		class OmniTgCalToFormatAdrsMap {

		public:
		    OmniTgCalToFormatAdrsMap ( ) { };

		    virtual ~OmniTgCalToFormatAdrsMap ( ) { };
    
		    virtual  TgCalToTgFormatAdrsMap& getTgCalToTgFrmtAdrsMap ( ) = 0;

		    virtual void display ( std::ostream& oStream = std::cout ) = 0;

		    static OmniTgCalToFormatAdrsMap* OmniTgCalToFormatAdrsMapInstance ( );

		};

	} // CalManager
    } // DMD
} // CSC


#endif // __OMNI_CAL_TO_FORMAT_ADRS_MAP_READER_H__

    

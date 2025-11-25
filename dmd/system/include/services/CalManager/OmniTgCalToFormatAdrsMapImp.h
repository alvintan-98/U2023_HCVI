#ifndef __OMNI_TG_CAL_TO_FORMAT_ADRS_MAP_IMP_H__
#define __OMNI_TG_CAL_TO_FORMAT_ADRS_MAP_IMP_H__


#include "OmniTgCalToFormatAdrsMap.h"

namespace CSC {
    namespace DMD {
	namespace CalManager {


		class OmniTgCalToFormatAdrsMapImp : public OmniTgCalToFormatAdrsMap {

		public:

		    static OmniTgCalToFormatAdrsMapImp* OmniTgCalToFormatAdrsMapImpInstance ( );

		    ~OmniTgCalToFormatAdrsMapImp ( );
    
		    TgCalToTgFormatAdrsMap& getTgCalToTgFrmtAdrsMap ( );

		    void display ( std::ostream& oStream = std::cout );

		private:

		    OmniTgCalToFormatAdrsMapImp ( );

		    void init ( );

		    static void deleteInstance ( );

		private:

		    TgCalToTgFormatAdrsMap              m_tgCalToTgFormatAdrsMap;

		    bool                                m_inLoadTimeInit;

		    static OmniTgCalToFormatAdrsMapImp* m_omniTgCalToFormatAdrsMapImp;

		};

	} // CalManager
    } // DMD
} // CSC


#endif // __OMNI_TG_CAL_TO_FORMAT_ADRS_MAP_IMP_H__

    

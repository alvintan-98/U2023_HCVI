#pragma once
#include <map>

namespace CSC {
  namespace DMD {
    namespace CalManager {
	    typedef std::map<int /*slot*/, double /*deltaValue*/> SlotDeltaValuesMap;

	    class SlotDeltaContainer {
	    public:
        SlotDeltaContainer();

        ~SlotDeltaContainer();


	    private:
        // the cal value is stored in the file
        // in milli, nano, peco etc seconds
        // this variable will be used to normalize the cal to seconds
        double m_deltaValueTimeScale;
        SlotDeltaValuesMap slotDeltaValues;
	    };

    } // namespace CalManager
  } // namespace DMD
} // namespace CSC

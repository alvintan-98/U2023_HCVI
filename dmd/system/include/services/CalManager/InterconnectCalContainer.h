#pragma once
#ifndef __INTERCONNECT_CAL_CONTAINER_H__
#define __INTERCONNECT_CAL_CONTAINER_H__

#include <iostream>
#include <map>


namespace CSC {
    namespace DMD {
	namespace CalManager {

	    //----------------------------------------------------------------------------
	    //
	    typedef std::map<unsigned int /* slot channel number */, 
		double> InterconnectCalVector;

	    const int SlotShift   = 16;
	    const int MsMask      = 0xFFFF;
	    const int ChnlMask    = 0xFFFF;

	    ///-------------------------------------------------------------------
	    //
	    class InterconnectCalContainer {
	    public:
		InterconnectCalContainer ( );

		~InterconnectCalContainer( );

		void setCalValueTimeScale ( double calValueTimeScale );

		void addCalValue(unsigned int slot,
				   unsigned int channelNumber,
				   double       calValue);

		double calValue(unsigned int slot,
				  unsigned int channelNumber );

		bool channelHasCalValue(unsigned int slot,
					  unsigned int channelNumber );
	    
		void display ( std::ostream& ostream,
			       bool          scaled );

	    private:

		unsigned int toMapIndex(unsigned int slot,
					  unsigned int channelNumber) {
		    return ((slot & MsMask) << SlotShift) | (channelNumber & ChnlMask);
		}
	    
		void toSlot(unsigned int  mapIndex,
				       unsigned int& slot,
				       unsigned int& channelNumber) {
		    slot          = (mapIndex >> SlotShift )   & MsMask;
		    channelNumber = mapIndex & ChnlMask;
		}

	    private:

		// this is the time scale in which the 
		// cal values are stored in the file
		double                  m_calValueTimeScale;

		InterconnectCalVector  m_interconnectCalValues;
	    };

	} // namespace CalManager
    } // namespace DMD
} // namespace CSC

#endif // __INTERCONNECT_CAL_CONTAINER_H__



    

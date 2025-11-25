#pragma once
#ifndef __VENUS_TYPE_H__
#define __VENUS_TYPE_H__

#include "CFatalException.h"
#include "CWarningException.h"

namespace CSC {
    namespace DMD {

	enum teVenusType { keVenusOther = 0, // leave this as the first entry
			   keVenus1,
			   keVenus2,
			   keVenus2R3,
			   keVenus3R7,
			   keVenus3R8};

	/*****************************************************************
	 *
	 */
	class VenusDieId {
	public:
	    VenusDieId (unsigned int slot, unsigned int channel, 
			 unsigned int dieId, teVenusType venusType )
		: m_slot ( slot ) , m_channel ( channel ), 
		m_dieId ( dieId ), m_venusType ( venusType ) { }

	    unsigned int getSlot ( ) const { return m_slot; }

	    unsigned int getChannel ( ) const { return m_channel; }

	    unsigned int getDieId ( ) const { return m_dieId; }

	    teVenusType getType ( ) const { return m_venusType; }

	    void setType ( teVenusType venusType ) { m_venusType = venusType; }

	    static inline bool isValidVenusType ( teVenusType venusType ) {
		return ( keVenus1   == venusType ||
			 keVenus2   == venusType ||
			 keVenus2R3 == venusType ||
			 keVenus3R7 == venusType ||
			 keVenus3R8 == venusType );
	    }

	    inline bool isValidVenusType ( ) const { return isValidVenusType ( m_venusType ); }

	    static inline teVenusType venusIdToVenusType ( unsigned int venusId ) {
		switch ( venusId ) {
		case 0x647 : return keVenus1;
		case 0x661 : return keVenus2;
		case 0x663 : return keVenus2R3;
		case 0x677 : return keVenus3R7;
		// SPR145600: Treat all the unknown rev as 3R8 to prevent uninitialized
		//            problem happen for future new rev Venus chip release.
		//            If there is any illegal ID return, the Vunus chip is 
		//            definitely under problem condition. The diag should 
		//            fail everywhere already.
		default    :
		case 0x678 : return keVenus3R8;
		};

		return keVenusOther;
	    }

	    static inline const char* venusTypeToStr ( teVenusType venusType ) {
		switch ( venusType ) {
		case keVenusOther: return "VenusOther";
		case keVenus1:     return "Venus1";
		case keVenus2:     return "Venus2";
		case keVenus2R3:   return "Venus2R3";
		case keVenus3R7:   return "Venus3R7";
		case keVenus3R8:   return "Venus3R8";
		};
		return "Unkonown VenusType";
	    }

	    inline const char* venusTypeToStr ( ) { return venusTypeToStr ( m_venusType ); }

	private:
	    unsigned int  m_slot;
	    unsigned int  m_channel;
	    unsigned int  m_dieId;
	    teVenusType   m_venusType;
	};

	/*****************************************************************
	 * Venus driver special exceptions.
	 */
	CSC_DEFINE_EXCEPTION(VenusTypeFatalException, CSCFatalException)
	CSC_DEFINE_EXCEPTION(VenusTypeWarningException, CSCWarningException)

    } // namespace DMD
} // namespace CSC

#endif // __VENUS_TYPE_H__

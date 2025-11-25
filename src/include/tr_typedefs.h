#ifndef TR_TYPEDEFS
#define TR_TYPEDEFS

/***********************************************************

	File: tr_typedefs.h

	Created: Rod Jackson/Futien Chen/Don Organ, Feb 24, 1989

	Purpose: Defines data types to be used throughout
		the Trillium software.

	History:
	  2-23-90 .MED. Added MM definitions for pins and timeset defines.
	  3-7-90  .MED. Made MM MAX_TPA 2 so we can test multi-TPA software.
			This should be changed back to one before shipment.
	  3-7-90  .MED.	Moved MAX_TPA, MAX_PINS, and PINS_PER_TPA to tester_config.h.
			Also moved RTLS enumerations to rtls_stubs.h.
	  3-12-90 .MED. Changed TR_MULTIPLE_xxx to TR_MULTI_xxx to match documentation.
	  3-13-90 .MED. Added alignment boundry data type for portability.
	  3-13-90 .MED. Added TR_NULL_PIN and TR_NULL_GROUP here so they can be used
			by both TC and TPA codes.
          10-19-90 VG   Added EV_ICON and EV_COM types
	  10-22-90 jrw Removed EV_COM from ev_type since it is derived from BASE_SHARED_OBJECT not BASE_SYMBOL.
				   Also added EV_CURSOR_CHANGE to ev_action enum type. 
	  10-25-90 jrw removed all extraneous ev_actions. Added EV_QUIT to ev_actions.
	   2-24-93 VAS  Added TPA number enumerated type, ev_tpa_num.
	                Revised macro TPA_RPC
		3-10-93 GLT added TIPattern to ev_types.
	   3-12-93 vas  Changed MM tr_tpa_number typedef to enum ev_tpa_num.
	  5-3-93   fh	Added EV_ACTION_SEQUENCE type.
	   6-25-93 vas  Added EV_CURRENT_PPMU_DLOG and EV_VOLTAGE_PPMU_DLOG enums
	   7-16-93 GLT  Added EV_SIGNAL_HEADER to ev_type enums
          10-05-93 ses  Added EV_WFCOMPILER and EV_X2_WFCOMPILER to ev_type enums
	    4-4-94 vas  Added more tester-dependent sizes
            8-16-95 JWY Added EV_CALIBRATION
          10-28-96 vas  Added EV_FOREMAN_RECONNECT
         10-30-96 DHJ LTXtr05918:  Added EV_FREQUENCY_DLOG
           4- 9-97 RST  Added EXEC_AUTOPROFILER enum in ev_action name.
           4-21-97 jcp  Added EV_CENTRAL_END_LOAD_TP and EXEC_END_LOAD_TP
          09-18-97 RST  Added EXEC_DLL_METHOD enum in ev_action name.
	  06-28-98 shah Moved ev_action to <evxa/EVXTypes.h> and
	                other types to <mtplib/evx_typedefs.hxx>
          10-02-98 vas  Revised to expand to 1024 pins for Fusion HF (SPR LTXsj22201)
          10-29-98 vas  TEMPORARY VERSION FOR BUILD UPDATES (SPR LTXsj22201)
	  05-22-02 hem  Revised to expand to 2048 pins for Fusion HF (SPR LTXun20184)

 *************************************************************/



#include <mtplib/mtp_boolean.h>
#include <mtplib/evxio_types.h>    /* moved EV_IO_* enums here - jrm*/
#include <limits.h>
#include <ccxx4_compat.hxx>
#include <evx_include/tester_resource.h>


/*****************************************************************************************/
/* Here's the policy on tester-dependent sizes across stages of the build:
	Sizes that need to be known at compile-time in Stage1 (such as for
	sizing an array, are defined large enough for all supported tester types
	in a const (or #define) that begins with EV_MAX_POSSIBLE_..., this should
	be used only for sizing data structures in Stage1.

	These sizes will then be defined for the tester type in either Stage2 or
	Stage3 with a const (of #define) definition as EV_MAX_... this should be
	used for sizing data structures in these Stages. The value of these
	can be made known to Stage1 via a (const) variable named ev_max_... This
	can be used for controlling loops.

	The actual number of resources configured should come only from the configuration
	data structures.

	For example, to support the D100 (which supports 512 pins) as well as the MM
	(which is limited to 256 pins), the following definitions would be used:
		Stage1:
			header.h
			+---------------------------------
			+	#define EV_MAX_POSSIBLE_TESTER_PINS 512	// Used in array sizings.
			+	extern const int ev_max_tester_pins;	// Indicates how many elements in
			+						// the array are valid for this
			+						// particular tester type.
			+---------------------------------

		Stage3 MM:
			header.h
			+---------------------------------
			+	#define EV_MAX_TESTER_PINS 256
			+	extern const int ev_max_tester_pins;
			+---------------------------------
			globals.cxx
			+---------------------------------
			+	extern const int ev_max_tester_pins = EV_MAX_TESTER_PINS;
			+---------------------------------

		Stage3 D100:
			header.h
			+---------------------------------
			+	#define EV_MAX_TESTER_PINS  512
			+	extern const int ev_max_tester_pins;
			+---------------------------------
			globals.cxx
			+---------------------------------
			+	extern const int ev_max_tester_pins = EV_MAX_TESTER_PINS;
			+---------------------------------

		These definitions are valid regardless of how many pins are configured for
		a particular tester.

	Presently (8/26/93) we are relying on #defines rather than const ints more than I would
	like - once we are on C++ 2.1 or higher across all files, we should be able to
	replace the #defines with consts.


Notes:
	There are two types of 'PINS': a) Tester channels (dependent on the tester hardware), and
	b) software pins (as defined in the Device Tool). The Tester channels are always called
	"TESTER_PIN" (upper or lower case may vary). Any name refering to PINS not preceeded by
	"TESTER" refers to software pins.

	The way we number resources vary with resource. We may also number differently from an
	internal perspective then from what our customer sees:
					Internal		External
		Tester Channels		start @ 0		start @ 0
		TPAs			start @ 0		start @ 0
		TestHeads		start @ 0 (except CM)	start @ 1
		DPS			start @ 0		start @ 1
		PMUs			start @ 0		start @ 1
		all Tester Memories	start @ 0		start @ 0
		everything else		start @ 0		start @ 0

*/

 /*************** Definitions for STAGE 1 ***************/


#define EV_MAX_POSSIBLE_TESTER_PINS_PER_TPA 2048
extern  const int ev_max_tester_pins_per_tpa;

#if !defined(PHASE_TM) && !defined(WIN32)
extern int MAX_TESTER_PINS;
#endif

extern int Config_Pins;

const int FX1_MAX_TESTER_PINS = 512; // Maxium tester pin for FX,HV,HS and HD for 16 channel per card.

#define EV_MAX_POSSIBLE_TESTER_PINS 12800 // PD1 x 40-slot

#define EV_MAX_POSSIBLE_PINS  16384  /* Need more SW pins then tester pins, This value is arbitrary. */
extern const int ev_max_pins;

#define EV_MAX_POSSIBLE_TPA 1			/* See also enum ev_tpa_num below. */
#define MAX_POSSIBLE_TPA EV_MAX_POSSIBLE_TPA	/* To aid in conversion to EV_MAX_POSSIBLE_TPA (DVO 8/26/93) */
extern const int ev_max_tpa;

#define EV_MAX_POSSIBLE_TEST_HEADS 2
extern const int ev_max_test_heads;

#define EV_MAX_POSSIBLE_DPS_PER_TPA 32
extern const int ev_max_dps_per_tpa;

#define EV_MAX_POSSIBLE_DPS 32
extern const int ev_max_dps;

#define EV_MAX_POSSIBLE_CBITS_PER_TPA 128
extern const int ev_max_cbits_per_tpa;
#define EV_MAX_HW_RESOURCES (EV_MAX_VALID_RESOURCE)




//Moved the remaining typedefs to <mtplib/evx_typedefs.hxx>
//Please add all new stuff to evx_typedefs.hxx so that the
//definitions can be used in both envision and cadence. -shah.
#include <mtplib/evx_typedefs.hxx> 

#include <ev_ns.hxx>

const int ev_MaxPossibleSites = 64;
const int ev_MaxPossibleSiteWords = ((ev_MaxPossibleSites + 31) / 32);

class ev_SiteMaskT {
    public:
        ev_SiteMaskT(int site = -1)
        {
	    // Initialize
	    for (int ii = 0; ii < ev_MaxPossibleSiteWords; ii++)
		Mask[ii] = 0;

	    if ((site >= 0) && (site < ev_MaxPossibleSites))
		SetBit(site);
        }
        ev_SiteMaskT(const ev_SiteMaskT &ot)
        {
	    for (int ii = 0; ii < ev_MaxPossibleSiteWords; ii++)
		Mask[ii] = ot.Mask[ii];
        }
        ~ev_SiteMaskT()
        {
        }

        ev_SiteMaskT &operator = (const ev_SiteMaskT &ot)
        {
	    for (int ii = 0; ii < ev_MaxPossibleSiteWords; ii++)
		Mask[ii] = ot.Mask[ii];
            return *this;
        }
        bool operator == (const ev_SiteMaskT &ot) const
        {
	    for (int ii = 0; ii < ev_MaxPossibleSiteWords; ii++)
		if (Mask[ii] != ot.Mask[ii])
		    return false;
	    return true;
        }
        bool operator != (const ev_SiteMaskT &ot) const
        {
	    for (int ii = 0; ii < ev_MaxPossibleSiteWords; ii++)
		if (Mask[ii] != ot.Mask[ii])
		    return true;
	    return false;
        }
        bool operator < (const ev_SiteMaskT &ot) const
        {
            int ii = 0;
            for (ii = 0; ii < ev_MaxPossibleSiteWords; ii++)
                if (Mask[ii] & ~ot.Mask[ii])
                    return false;
            for (ii = 0; ii < ev_MaxPossibleSiteWords; ii++)
                if (Mask[ii] != ot.Mask[ii])
                    return true;
            return false;
        }
        bool operator <= (const ev_SiteMaskT &ot) const
        {
            for (int ii = 0; ii < ev_MaxPossibleSiteWords; ii++)
                if (Mask[ii] & ~ot.Mask[ii])
                    return false;
            return true;
        }
        bool operator > (const ev_SiteMaskT &ot) const
        {
            int ii = 0;
            for (ii = 0; ii < ev_MaxPossibleSiteWords; ii++)
                if (ot.Mask[ii] & ~Mask[ii])
                    return false;
            for (ii = 0; ii < ev_MaxPossibleSiteWords; ii++)
                if (Mask[ii] != ot.Mask[ii])
                    return true;
            return false;
        }
        bool operator >= (const ev_SiteMaskT &ot) const
        {
            for (int ii = 0; ii < ev_MaxPossibleSiteWords; ii++)
                if (ot.Mask[ii] & ~Mask[ii])
                    return false;
            return true;
        }
        ev_SiteMaskT &operator &= (const ev_SiteMaskT &ot)
        {
            for (int ii = 0; ii < ev_MaxPossibleSiteWords; ii++)
                Mask[ii] &= ot.Mask[ii];
            return *this;
        }
        ev_SiteMaskT operator & (const ev_SiteMaskT &ot) const
        {
            ev_SiteMaskT temp = *this;
            temp &= ot;
	    return temp;
        }
        ev_SiteMaskT &operator |= (const ev_SiteMaskT &ot)
        {
            for (int ii = 0; ii < ev_MaxPossibleSiteWords; ii++)
                Mask[ii] |= ot.Mask[ii];
            return *this;
        }
        ev_SiteMaskT operator | (const ev_SiteMaskT &ot) const
        {
            ev_SiteMaskT temp = *this;
            temp |= ot;
            return temp;
        }
        bool Empty() const
        {
            for (int ii = 0; ii < ev_MaxPossibleSiteWords; ii++)
                if (Mask[ii] != 0)
                    return false;
            return true;
        }
        bool Intersection(const ev_SiteMaskT &ot) const
        {
            for (int ii = 0; ii < ev_MaxPossibleSiteWords; ii++)
                if (Mask[ii] & ot.Mask[ii])
                    return true;
            return false;
        }
        bool IsBitSet(int bit) const
        {
            if ((bit >= 0) && (bit < ev_MaxPossibleSites))
                return (Mask[bit >> 5] & (1 << (bit & 0x1F))) ? true : false;
            return false;
        }
        void SetBit(int bit)
        {
            if ((bit >= 0) && (bit < ev_MaxPossibleSites))
                Mask[bit >> 5] |= (1 << (bit & 0x1F));
        }
        void SetAllBits()
        {
	    for (int ii = 0; ii < ev_MaxPossibleSiteWords; ii++)
		Mask[ii] = 0xFFFFFFFF;
        }
        void ResetAllBits()
        {
	    for (int ii = 0; ii < ev_MaxPossibleSiteWords; ii++)
		Mask[ii] = 0;
        }
        void ResetBit(int bit)
        {
            if ((bit >= 0) && (bit < ev_MaxPossibleSites))
                Mask[bit >> 5] &= ~(1 << (bit & 0x1F));
        }
	void SetWord(int wn, unsigned32 val, bool DoClear)
	{
	    if (DoClear)
		ResetAllBits();
            if ((wn >= 0) && (wn < ev_MaxPossibleSiteWords))
	        Mask[wn] = val;
	}
        unsigned32 GetWord(int wn) const
        {
            if ((wn >= 0) && (wn < ev_MaxPossibleSiteWords))
                return Mask[wn];
            return 0;
        }
        unsigned64 GetLongWord() const
        {
            return Mask[0] | (unsigned64(Mask[1]) << 32);
        }
    private:
        unsigned32 Mask[ev_MaxPossibleSiteWords];
};

#endif

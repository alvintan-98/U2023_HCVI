#ifndef evPIN_HXX
#define evPIN_HXX

/*********************************************************************/
/* This defines the pin and tester channels used in the TPA          */
/* The difference between the evPin and evTestCh is mapping. All     */
/* evPin values goes through the pin mapping structure and evTestCh  */
/* are treated as that, tester channels. An int is by default a      */
/* tester channel, so evPin(int value) will treat value like a tester*/
/* channel and not a pin value.                                      */
/*********************************************************************/
#include <stdio.h>
#ifndef TR_TYPEDEFS
#include <tr_typedefs.h>
#endif
//#ifndef TESTER_CONFIG_H
//#include <tester_config.h>
//#endif
#ifndef PRIMITIVES_H
#include <primitives.h>
#endif

class EV_Pgid;
class evPin;	
class evTestCh;

#define EV_MAX_EVPIN_NUMBER	(EV_MAX_POSSIBLE_PINS + EV_MAX_HW_RESOURCES) /* the other half for Tester Channels */

class evPin {
	private:
		int	pin;
	public:
		int Get() const			{ return pin; };
		void SetEND();
		int Set(int value)		
		{ 
			pin = (value < EV_MAX_EVPIN_NUMBER && value >= 0 ? value : TR_NULL_PIN); 
			return pin; 
		}

		evPin(const evPin &value)	{ Set(value.Get()); }
		evPin(const evTestCh &value);
		evPin(int value)		{ Set(value + EV_MAX_POSSIBLE_PINS); }
		evPin()				{ SetEND(); }

		~evPin() 			{ pin = 0; }

		void DebugDump(FILE *file = stderr, int indent = 0) const;

		int MapToTestCh(int site = 0) const;
		int MapToFilteredTestCh(int site = 0) const;

		operator int() const 		{ return MapToTestCh(1); }
		const evPin &operator =(const evPin &from) { Set(from.Get()); return *this; }
		const evPin &operator =(const evTestCh &from);
		const evPin &operator =(int from) { Set(from); return *this; }
		evPin(const EV_Pgid &value);


		static const evPin EndOfPin;
};


class evTestCh {
	private:
		int	tester_channel;
	public:
		int Get() const			{ return tester_channel; }
		int Set(int value);		

		evTestCh() 				{ tester_channel = TR_NULL_PIN; }
		evTestCh(int value) 			{ Set(value); }
		evTestCh(const evTestCh &value)		{ Set(value.Get()); }
		evTestCh(const evPin &value, int site = 0);	/* convert to evTestCh through the pin map */

		~evTestCh() 			{ tester_channel = TR_NULL_PIN; };

		void DebugDump(FILE *file = stderr, int indent = 0) const;

		operator int() const		{ return tester_channel; }
		const evTestCh &operator =(const evPin & FOR_WARNING( from ) ) { EV_WARNING1(FALSE,"You cannot create evTestCh from evPin without site information pin = %d ", from.Get()); return *this; }
		const evTestCh &operator =(const evTestCh &from) { Set(from.Get()); return *this; }
		const evTestCh &operator =(int from) { Set(from); return *this; }
};

#if !defined(PHASE_TPA) || !defined(TMS)

#ifndef PIN_GROUP_ID_HXX
#include <Pgid.hxx>
#endif
inline evPin::
evPin(const EV_Pgid &value)	
{
	Set((int) value);
}

#endif

inline const evPin &evPin::
operator =(const evTestCh &from) 
{
	Set(from.Get()); 
	return *this;
}

#endif /* evPIN_HXX */

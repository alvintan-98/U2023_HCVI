// SPR# 88817
// For evPinIterator or evChannelIterator, the iterator will return the first
// element twice.  So here's the way to use these iterators:
//
// evPinIterator pin_iter( pgid );
// pin_iter.Start();
// for( EV_Pgid pin = pin_iter.Next(); !pin_iter.Done(); pin = pin_iter.Next() )
//    ....
//
// It has been this way for a long time.  People have been using it this way
// eversince.  To change this means we have to change all the existed codes too.

#ifndef EVITERATOR_HXX
#define EVITERATOR_HXX

#ifndef evPIN_HXX
#include <evPin.hxx>
#endif
#ifndef evPINMAP_HXX
#include <evPinMap.hxx>
#endif


#if TPA
#define evITERATOR_RTN_TYPE int
#define evITERATOR_PIN_TYPE int
#else
#define evITERATOR_RTN_TYPE const EV_Pgid
#define evITERATOR_PIN_TYPE EV_Pgid
#endif

/********************* evSinglePinIterator *********************/

/* evSinglePinIterator iterates through a single pin to get the tester channels 			*/
/*   Why such a long name, well you need to talk to the person who imposed iterator as a name becaue	*/
/*   that is what all the important C++ gurus uses. 							*/
/* 													*/
#if TPA

class TPASinglePinIterator	
{
	private:
		int index;
		ev_SiteNumber site;
		int Mapped;
		evPin Pin;

		void ResetIndex() { index = 0; site = 1; }
	public:
		/* to keep some of the TPA stuff alive */
		TPASinglePinIterator(int pin, int mapped = TRUE);
		TPASinglePinIterator(const evPin &pin, int mapped=TRUE);
		~TPASinglePinIterator();

		void SetPin(const evPin &pin);
		void SetPin(int pgid);

		int Next();
		int Start()			{ ResetIndex(); return Next(); }
		boolean Done() const 		{ return((boolean) (site == ev_NoSite)); }

		const evPin &GetPin() const 	{ return Pin; }
		ev_SiteNumber GetSite() const 	{ return site; }
};

inline void TPASinglePinIterator::
SetPin(int pgid)
{
	ResetIndex();
	Pin.Set(pgid);
}


inline TPASinglePinIterator::
~TPASinglePinIterator()
{
	ResetIndex();
	Pin = TR_NULL_PIN;
}

inline void TPASinglePinIterator::
SetPin(const evPin &pin)
{
	ResetIndex();
	Pin = pin;
}

inline TPASinglePinIterator::
TPASinglePinIterator(const evPin &pin, int mapped) : 
	Mapped(mapped)
{
	SetPin(pin);
}

// ***************************************************************************** 

class TPAPinIterator
{
	private:
		int Index;
		evITERATOR_RTN_TYPE Pin;
		evPin *ptr;	/* points to the pin loop */
		int NextPinGrp();
		int NextPin();
	public:
		TPAPinIterator ( const EV_Pgid &);
		TPAPinIterator ( int pgid );	/* keep the TPA stuff alive */
		~TPAPinIterator ();
		
		void SetPgid(int pgid);		/* keep the TPA stuff alive */
		void SetPgid( const EV_Pgid &);

		evITERATOR_RTN_TYPE Start();
		evITERATOR_RTN_TYPE Next();
		boolean Done() const 		{ return((boolean) (Pin == TR_NULL_PIN)); }
		evITERATOR_RTN_TYPE GetPin() const { return ( ptr != NULL ? 
					(Index > 0 ? ptr[Index-1].Get() : ptr[0].Get()) : Pin); }
};

class TPAChannelIterator
{
	private:
		TPASinglePinIterator SPinLoop;
		TPAPinIterator PinLoop;
		int channel;

	public:
		TPAChannelIterator(const EV_Pgid &pgid, int mapped=TRUE);
		TPAChannelIterator(int pgid, int mapped=TRUE);
		~TPAChannelIterator()		{ }

		void SetPgid(int pgid);		/* keep the TPA stuff alive */
		void SetPgid( const EV_Pgid &);
		int Channel() const { return channel; }

		int Start();
		int Next();
		boolean Done() const			{ return((boolean) (PinLoop.Done())); }

		ev_SiteNumber Site() const		{ return SPinLoop.GetSite(); }
};



#else 	// #if TPA

class evSinglePinIterator	
{
	private:
		int index;
		ev_SiteNumber site;
		int Mapped;
		EV_Pgid Pin;
		const ev_SiteInfo *SiteInfo;

		void ResetIndex() { index = 0; site = 1; }
	public:
		/* to keep some of the TPA stuff alive */
		evSinglePinIterator(int pin, int mapped = TRUE, const ev_SiteInfo *Site = (const ev_SiteInfo *) NULL );
		~evSinglePinIterator();

		void SetPin(int pgid);

		int Next();
		int Start()			{ ResetIndex(); return Next(); }
		boolean Done() const 		{ return((boolean) (site == ev_NoSite)); }

		const EV_Pgid &GetPin() const 	{ return Pin; }
		ev_SiteNumber GetSite() const 	{ return site; }
};

class evPinIterator
{
	private:
		int NumPins;	/* from the original TC implementation */
		int CurPosition;
		int *PinList;
		int SinglePin;
	public:
		evPinIterator ( const EV_Pgid &);
		evPinIterator ( int pgid );	/* keep the TPA stuff alive */
		~evPinIterator ();
		
		void SetPgid(int pgid);		/* keep the TPA stuff alive */
		void SetPgid( const EV_Pgid &);

		evITERATOR_RTN_TYPE Start();
		evITERATOR_RTN_TYPE Next();
		boolean Done() const 		{ return((boolean) (CurPosition > NumPins)); }
		evITERATOR_RTN_TYPE GetPin() const { return ( PinList != NULL && (NumPins > 0) ? PinList[NumPins - 1] : 0); }
};


/* evChannelIterator iterates through a pin or pin group and get the tester channels */
// Please see the comment on how to use this at the top of the file
class evChannelIterator
{
	private:
		evSinglePinIterator SPinLoop;
		evPinIterator PinLoop;
		int channel;

	public:
		evChannelIterator(const EV_Pgid &pgid, int mapped=TRUE, const ev_SiteInfo *SiteInfo = (const ev_SiteInfo *) NULL);
		evChannelIterator(int pgid, int mapped=TRUE, const ev_SiteInfo *SiteInfo = (const ev_SiteInfo *) NULL);
		~evChannelIterator() 	{ }

		void SetPgid(int pgid);		/* keep the TPA stuff alive */
		void SetPgid( const EV_Pgid &);
		int Channel() const { return channel; }

		int Start();
		int Next();
		boolean Done() const			{ return((boolean) (PinLoop.Done())); }

		ev_SiteNumber Site() const		{ return SPinLoop.GetSite(); }
};


/******************************************** Inlines *****************************************/

/********************* evSinglePinIterator *********************/

inline void evSinglePinIterator::
SetPin(int pgid)
{
	ResetIndex();
	Pin = pgid;
}


inline evSinglePinIterator::
~evSinglePinIterator()
{
	ResetIndex();
	Pin = TR_NULL_PIN;
}

#endif 		// else if TPA

#endif

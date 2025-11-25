#ifndef evPINMAP_HXX
#define evPINMAP_HXX

class evPinMap;
class evMultiPinMap;

#include <stdio.h>
#ifndef PIN_GROUP_ID_HXX
#include <Pgid.hxx>
#endif
#ifndef evPIN_HXX
#include <evPin.hxx>
#endif
#ifndef MULTISITE_HXX
#include <Multisite.hxx>
#endif

class evPinMap {
	friend class evMultiPinMap;
	private:
		evTestCh Channel[EV_MAX_EVPIN_NUMBER];

	public:
		evPinMap();
		evPinMap(evPinMap &PinMap);
		~evPinMap();

		void ResetMapping(int MapOneToOne = 0);
		void ClearMapping();
		void SetMapping(int size, int *pins, int *mapping);
		void SetMapping(int size, evPin *pins, evPinMap *TargetMapping = (evPinMap *) NULL);
		void SinglePinUpdate (int From, int To,  evPinMap *mapping);		/* Used for single pin filter */
	private:
		int GetInt(const evPin &pin) { return (int) Channel[pin.Get()]; }
	public:
// 		int FindPin( int channel ) const;
// 		int FindPin( const evTestCh &channel ) const;
		void DebugDump(FILE *file = stderr, int indent = 0);
};

class evMultiPinMap {
	friend class evPin;
	private:
		evPinMap *Map[ev_MaxSite+1];		/* indexed per site */

		static evMultiPinMap *AllPinWriteMap;		/* when all pin write is set, the pin map is one to one 
								   for non-defined pins */
		static evMultiPinMap *NormalMap;		/* stores the non-allpinwrite map */

	public:	
		static ev_SiteNumber ActiveWorkingIndex[ev_MaxSite+1];	/* index of the current valid maps */
		static ev_PackedSiteInfo ActiveWorkingSites;		/* sites from which the above is made */
		static evMultiPinMap *WorkingMap;		/* current working pin map */

		evMultiPinMap();
		evMultiPinMap(evMultiPinMap &MultiPinMap);

		~evMultiPinMap();

		void ResetMapping(int OneToOne = 0, ev_SiteNumber site = ev_AllSites);
		void SetMapping(int size, int *pins, int *mapping, ev_SiteNumber site = 0);
		void SetMapping(int size, evPin *pins, const evMultiPinMap &PinMap);

		void SinglePinUpdate (int From, int To);

		void DebugDump(FILE *file = stderr, int indent = 0) const;

		void SetWorkingMap(ev_PackedSiteInfo &site);

	private:
		int GetMapped(const evPin &pin, ev_SiteNumber Site = 0) const
		{
			return (Map[Site] != NULL ? (int)Map[Site]->GetInt(pin) : TR_NULL_PIN);
		}
		int GetFilteredMapped(const evPin &pin, ev_SiteNumber Site = 0) const;
	public:	

		int Get(const evPin &pin, ev_SiteNumber Site = 0) const 
		{
			return (Map[Site] != NULL ? pin.Get() : TR_NULL_PIN);
		}

// 		static int FindPinAndSite ( int channel, ev_SiteNumber &Site);
// 		static int FindPinAndSite ( const evTestCh &channel, ev_SiteNumber &Site);

		static void SetAllPinWrite(int Set);
		static int GetTesterChannel(const evPin &pin, int &site, int &site_index);
		static int GetMappedTesterChannel(const evPin &pin, int &site, int &site_index);
// 		static int GetFilteredTesterChannel(const evPin &pin, int &site, int &site_index);
// 		static int GetFilteredMappedTesterChannel(const evPin &pin, int &site, int &site_index);
		static void ResetStaticMembers();
		
		
};

class evResourceMap {
 	private:
		unsigned16 Map[EV_MAX_EVPIN_NUMBER][ev_MaxResourceType];
		int CPMU;
	public:
		evResourceMap ();
		~evResourceMap ();

		void SetMap (int pin, int *Res, int size);
		void SetCentralPMU (int Res)	{ CPMU = Res; }
                int GetCentralPMU () const	{ return CPMU; }
};


#endif /* evPINMAP_HXX */

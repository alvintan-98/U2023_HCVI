#ifndef _SITE_CONTROL_INCLUDED_



class _siteStatus_; // Internal class
/******************************************************************************\
\******************************************************************************/

class siteControl {
private:
    _siteStatus_      **Site2ModDut;
    _siteStatus_      ***ModDut2Site;
    _siteStatus_      *refSite;

    bool              _serializeDutTest;
    int               *serDuts;
	bool              _serModCompleted;
	int               _serModDone;
	int               _serDutCount;
	unsigned int      _dutRatio;

    int               *activeTestSites;
    int               *isPass;
    int               *hardBin;
    int               *softBin;

    int               _hbModVal;
    int               _sbModVal;

    int               _ms;
    int               _mm;
    int               _md;

    int               _maxMods;
    int               _maxDutsPerMod;
    int               _DutsPerMod;
    int               _maxSites;
    int               _numEquipSites;
    bool              _sitesOneBased;

    int               _activeCount;

    bool _test_smd(int s, int m, int d = 0);
    bool _test_site(int s);
    void _common_init(void);
    bool _isActive(int s);
    bool _activate_equip_site(int s);
    bool _actTestSite(int mod, int dut);
	int  _intGetSite(int mod, int dut = 0);
	


public:

    siteControl();
    siteControl(int maxMods, int maxDutsPerMod);
    ~siteControl();


    bool addSite(int site, int mod, int dut = 0);
    bool smfAddSite(int site, int mod, int dut = 0);

    bool ActivateTesterSite(int mod, int dut);
    bool ActivateTesterSite(int site);

	// Will review later for other ratios, however at the moment, only allowing 2
	inline bool setDutsRatio(unsigned int dutsRatio) 
		{ if (dutsRatio != 2) return false; _dutRatio = dutsRatio; return true; }
	inline unsigned int DutRatio(void) { return _dutRatio; }

    bool isActive(int mod, int dut);
    bool isActive(int site);


	int  getNumMods(void);
	int  getNumDutsPerMods(void);

	bool testerSmfSites(void);

    bool activateEquipSite(int site);
	bool clearActiveTestSites(void);

    int  getActiveCount(void);
    int  setNumEquipSites(int numSites);
    int  getNumTesterSites(void);

    bool removeSite(int site);
    int  getSite(int mod, int dut = 0);
    int  getMod(int site);
    int  getDut(int site);
    bool getModAndDut(int site, int *mod, int *dut);
    int  getSiteCount(void);
    int  getMaxSites(void) { return _maxSites; }
    int  getMaxMods(void) { return _maxMods; }
    int  getMaxDutsPerMod(void) { return _maxDutsPerMod; }
	bool equipSite2testerSite(int eSite, int *tSite);
	int  setTesterDutsPerMod(int nDuts);
	bool modFinishedTest(int *mod = NULL);

    inline int  getNumEquipSites(void) { return _numEquipSites; }

    inline int  *getActiveTestSites(void) { return activeTestSites; }
    inline int  *getPassFail(void)  { return isPass; }
    inline int  *getHardBins(void)  { return hardBin; }
    inline int  *getSoftBins(void)  { return softBin; }

    bool setXYtranslation(int site, int x, int y);
    bool getXYtranslation(int site, int *x, int *y);
    bool getXYtranslation(int mod, int dut, int *x, int *y);
    
    void setBinModifier(int hbm, int sbm = 0);
    void setBinModSync(void);
    int  gethBinDec(void) {return _hbModVal; }

    bool isTesting(void);
    bool endTest(int mod, int dut, int pf, int hb, int sb);
    bool inTest(int site);

    bool serializeDutTest(bool s, int serializeDuts);
    bool serializeDutTest(void) { return _serializeDutTest; }

    void forceEndAllTests(int hb, int sb);

	bool checkRatioSwitch(unsigned int module, unsigned int& nextModule);

	bool getTesterRatioOffset(unsigned int& maskOffset);
	bool setRatioModIsTesting(unsigned int whichMod);


 };

    
/******************************************************************************\
\******************************************************************************/
#define _SITE_CONTROL_INCLUDED_
#endif // _SITE_CONTROL_INCLUDED_

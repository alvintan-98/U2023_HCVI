#include "stdafx.h" // Find out which headers are really needed so as to make this independant of the project.
#include <string.h>
#include "site_control.h"

#define __USE_OLD_TRY_EXCEPT_METHOD__ 1

/******************************************************************************\
\******************************************************************************/

class _siteStatus_ {
private: // Not needed as this is the default for the start parameters, makes class neater.
    static int _num_sites_;
	static unsigned int _numMods_;
    static int _num_tester_duts_;
    static int _duts_testing_;
	static unsigned int	*_dpmActive_;
	static bool *_ratioModInTest_;
    int  _site;
    int  _mod;
    int  _dut;
    bool _smf_active;
    bool _tester_active;
    bool _equip_active;
    bool _active;
    bool _inTest;
    int  _xTrans;
    int  _yTrans;
	int  _testerTransSite;

    void InitSiteStatus(void);
public:
    void setTranslation(int site, int mod, int dut = 0);

    _siteStatus_(void) {InitSiteStatus(); setTranslation(0, 0, 0);}
    _siteStatus_(int site, int mod) {InitSiteStatus(); setTranslation(site, mod);}
    _siteStatus_(int site, int mod, int dut) {InitSiteStatus(); setTranslation(site, mod, dut);}

    ~_siteStatus_(void) {_num_sites_--;}


	void init_dpmActive(int numMods) {
		_numMods_ = numMods;
		if (_dpmActive_ != NULL) delete [] _dpmActive_;
		if (_ratioModInTest_ != NULL) delete [] _ratioModInTest_;
		_dpmActive_ = new unsigned int [numMods];
		_ratioModInTest_ = new bool [numMods];
		int i;
		for (i = 0; i < numMods; i++) {
			_dpmActive_[i] = 0;
			_ratioModInTest_[i] = false;
		}
	}


    bool isActive(void) {return _active;}
    bool updateActive(void) { if (_smf_active && _tester_active && _equip_active) _active = true; else _active = false; return _active;}


    bool startTest(void) { 
		if (_active && !_inTest) {
			_inTest = true; _duts_testing_++; _dpmActive_[_mod]++; return true;
		} else return false;
	}

    bool endTest(void) { 
		if (_active && _inTest) {
			_inTest = false; _duts_testing_--; equipActive(false); 
			_dpmActive_[_mod]--; 
			if (!_dpmActive_[_mod]) _ratioModInTest_[_mod] = false;
			return true;
		}
		else return false;
	}

    inline bool inTest(void) { return _inTest; }

    void resetTest(void) { if (_inTest) {_inTest = false; _duts_testing_--;} }

    int getSite(void) { return _site; }
    int getMod(void) { return _mod; }
    int getDut(void) { return _dut; }

    int get_numTesterDuts(void) { return _num_tester_duts_; }

    inline int getDutsTesting(void) { return _duts_testing_; }

    inline void XYtrans(int *x, int *y) { *x = _xTrans; *y = _yTrans; }
    inline void XYtrans(int x, int y) { _xTrans = x; _yTrans = y; }


    bool smfActive(bool active) {_smf_active = active; return _smf_active; }
    bool testerActive(bool active);
    bool equipActive(bool active) {_equip_active = active; return updateActive(); }

    bool smfActive(void) { return _smf_active; }
    bool modActive(void) { return _tester_active; }
    bool dutActive(void) { return _tester_active; }
    bool equipActive(void) { return _equip_active; }

    int  getSiteCount(void) { return _num_sites_; }
    void resetCounts(void) { _num_sites_ = 0; _duts_testing_ = 0; }

	int testerTransSite(void) { return _testerTransSite; }
	int testerTransSite(int t) { _testerTransSite = t ; return _testerTransSite; }

	bool checkRatio(unsigned int module, unsigned int nextModule) {
		return ((!_ratioModInTest_[nextModule]) && ((!_dpmActive_[module]) && (_dpmActive_[nextModule])));
	}

	bool ratioModTesting(unsigned int whichMod) {if (whichMod >= _numMods_) return false; _ratioModInTest_[whichMod] = true; return true; }


};
int _siteStatus_::_duts_testing_ = 0;
int _siteStatus_::_num_tester_duts_ = 0;
int _siteStatus_::_num_sites_ = 0;
unsigned int *_siteStatus_::_dpmActive_ = NULL;
bool *_siteStatus_::_ratioModInTest_ = NULL;
unsigned int _siteStatus_::_numMods_ = 1;


void _siteStatus_::InitSiteStatus(void)
{
    _smf_active = false;
    _tester_active = false;
    _equip_active = false;
    _active = false; 
    _inTest = false;
    _num_sites_++;
    _xTrans = 0;
    _yTrans = 0;
	_testerTransSite = 0;
}


void _siteStatus_::setTranslation(int site, int mod, int dut)
{
    _site = site;
    _mod = mod;
    _dut = dut;

    _xTrans = _mod;
    _yTrans = _dut;
}

bool _siteStatus_::testerActive(bool active)
{
    if (_tester_active) {
        if (!active) {
            _num_tester_duts_--;
            _tester_active = active;
        }
    }
    else {
        if (active) {
            _num_tester_duts_++;
            _tester_active = active;
        }
    }
    return _tester_active;
}


/******************************************************************************\
\******************************************************************************/

siteControl::siteControl()
{
	// GIL MUST DO BETTER WAY! DutMask is DUTWORDS(64) * ULONG(32) = 2048
	// We are using maxDutsPerMod, so _maxMods = 2048 / _maxDutsPerMod = 256
    _maxMods = 256;
    _maxDutsPerMod = 8;

    _common_init();
}

siteControl::siteControl(int maxMods, int maxDutsPerMod)
{
    _maxMods = maxMods;
    _maxDutsPerMod = maxDutsPerMod;


    _common_init();
}    


void siteControl::_common_init(void)
{
    _maxSites = _maxMods * _maxDutsPerMod;
    _ms = _maxSites-1;
    _mm = _maxMods-1;
    _md = _maxDutsPerMod-1;
    _activeCount = 0;
    _numEquipSites = 0;
    _sitesOneBased = false;
    _serializeDutTest = false;
	_serModCompleted = false;
	_serModDone = 0;
	_serDutCount = 1;
	_dutRatio = 1;

    int i, j;

    ModDut2Site = new _siteStatus_ ** [_maxMods];

    for (i = 0; i < _maxMods; i++) {
        ModDut2Site[i] = new _siteStatus_ * [_maxDutsPerMod];
        for (j = 0; j < _maxDutsPerMod; j++) {
            ModDut2Site[i][j] = (_siteStatus_ *) NULL;
        }
    }

    Site2ModDut  = new _siteStatus_ * [_maxSites];

    activeTestSites    = new int [_maxSites];
    isPass       = new int [_maxSites];
    hardBin      = new int [_maxSites];
    softBin      = new int [_maxSites];

    serDuts      = new int [_maxMods];

    for (i = 0; i < _maxMods; i++) serDuts[i] = _maxDutsPerMod;


    for (i = 0; i < _maxSites; i++) {
        Site2ModDut[i] = (_siteStatus_ *) NULL;
        activeTestSites[i] = 0;
        isPass[i] = 0;
        hardBin[i] = 0;
        softBin[i] = 0;
    }

    _hbModVal = 0;
    _sbModVal = 0;

    refSite = new _siteStatus_;
    refSite->resetCounts();

	refSite->init_dpmActive(_maxMods);
}

siteControl::~siteControl()
{
#if 0 // Need to do cleanup, letting OS do it for the moment.
    int i;

    for (i = 0; i < _maxSites; i++) {
        if (Site2ModDut[i] != (_siteStatus_ *) NULL) delete Site2ModDut[i];
    }

    delete * Site2ModDut;

    for (i = 0; i < _maxMods; i++) delete * ModDut2Site[i];

    delete ** ModDut2Site;

    delete refSite;

//    i++;
#endif
}

bool siteControl::_test_smd(int s, int m, int d)
{ // Needed for unwinding that occours in addSite().

    if ((s < 0) || (s > _ms))  return false;
    if ((m < 0) || (m > _mm))  return false;
    if ((d < 0) || (d > _md))  return false;

    return true;
}

bool siteControl::_test_site(int s)
{ // Needed for unwinding that occours in addSite().

    if ((s < 0) || (s > _ms))  return false;

    return true;
}


bool siteControl::smfAddSite(int site, int mod, int dut)
{ 
    bool ret; 
    if ((ret = addSite(site, mod, dut))) Site2ModDut[site]->smfActive(true);

    if (Site2ModDut[0] == NULL) _sitesOneBased = true;
    else _sitesOneBased = false;
    
    return ret;
}

int siteControl::getSiteCount(void)
{
    return refSite->getSiteCount();
}


bool siteControl::addSite(int site, int mod, int dut)
{
    _siteStatus_ *mds, *smd;
        
    if (_test_smd(site, mod, dut) == false) return false;

    mds = ModDut2Site[mod][dut];
    smd = Site2ModDut[site];

    
    if (mds || smd) { // Need to delete old translation first
        int diffSites = 1;
        if (mds && smd) { // Both are active, check they are the same...
            if (mds->getSite() == smd->getSite()) { // We have the same node, so just delete one.
                delete mds;
                ModDut2Site[mod][dut] = (_siteStatus_ *) NULL;
                Site2ModDut[site] = (_siteStatus_ *) NULL;
                diffSites = 0;
            }   
        }

        if (diffSites) { // do each individually
            if (mds) {
                int s = mds->getSite();
                delete mds;
                ModDut2Site[mod][dut] = (_siteStatus_ *) NULL;
                Site2ModDut[s] = (_siteStatus_ *) NULL;
            }
            if (smd) {
                int m = smd->getMod();
                int d = smd->getDut();
                delete smd;
                ModDut2Site[m][d] = (_siteStatus_ *) NULL;
                Site2ModDut[site] = (_siteStatus_ *) NULL;
            }
        }
    }
            
    
    // New site translation, there was no previous sites here, should be the norm
    mds = new _siteStatus_;
    if (!mds) return false;
    mds->setTranslation(site, mod, dut);
    ModDut2Site[mod][dut] = mds;
    Site2ModDut[site] = mds;

	if (_serializeDutTest) { // Special case on K1, need to update once K2 is active.
		mds->testerTransSite(mod);
	}
	else {
		mds->testerTransSite((mod*_DutsPerMod)+dut);
	}

    return true;
}

int  siteControl::setTesterDutsPerMod(int nDuts)
{

	_DutsPerMod = nDuts;
	return _DutsPerMod;
}


bool siteControl::serializeDutTest(bool s, int serializeDuts)
{ 
	_serializeDutTest = s;
	_serDutCount = serializeDuts;
	return _serializeDutTest; 
}

 bool siteControl::removeSite(int site)
{
    if (!_test_site(site)) return false;

    _siteStatus_ *smd = Site2ModDut[site];
    if (smd == (_siteStatus_ *) NULL) return false;

    int m = smd->getMod();
    int d = smd->getDut();

    delete smd;

    ModDut2Site[m][d] = (_siteStatus_ *)NULL;
    Site2ModDut[site] = (_siteStatus_ *)NULL;

    return true;
}
    
    
int  siteControl::getSite(int mod, int dut)
{
    int s;

	if (_serializeDutTest) {
		dut = serDuts[mod];
	}

#if __USE_OLD_TRY_EXCEPT_METHOD__
    __try { s = ModDut2Site[mod][dut]->getSite(); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return -1; }  // array over/under flow so false.
#else
    try { s = ModDut2Site[mod][dut]->getSite(); }
    catch (...) { s = -1; }  // array over/under flow so false.
#endif // __USE_OLD_TRY_EXCEPT_METHOD__

    return s;
}

int  siteControl::_intGetSite(int mod, int dut)
{
    int s;

#if __USE_OLD_TRY_EXCEPT_METHOD__
    __try { s = ModDut2Site[mod][dut]->getSite(); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return -1; }  // array over/under flow so false.
#else
    try { s = ModDut2Site[mod][dut]->getSite(); }
    catch (...) { s = -1; }  // array over/under flow so false.
#endif


    return s;
}

int  siteControl::getMod(int site)
{
    int m;

#if __USE_OLD_TRY_EXCEPT_METHOD__
    __try { m = Site2ModDut[site]->getMod(); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return -1; }  // array over/under flow so false.
#else
    try { m = Site2ModDut[site]->getMod(); }
    catch (...) { m = -1; }  // array over/under flow so false.
#endif // __USE_OLD_TRY_EXCEPT_METHOD__

    return m;
}

int  siteControl::getDut(int site)
{
    int d;

#if __USE_OLD_TRY_EXCEPT_METHOD__
    __try { d = Site2ModDut[site]->getDut(); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return -1; }  // array over/under flow so false.
#else
    try { d = Site2ModDut[site]->getDut(); }
    catch (...) { d = -1; }  // array over/under flow so false.
#endif // __USE_OLD_TRY_EXCEPT_METHOD__

    return d;
}

bool siteControl::getModAndDut(int site, int *mod, int *dut)
{
	bool retVal = true;
#if __USE_OLD_TRY_EXCEPT_METHOD__
    __try {
        *mod = Site2ModDut[site]->getMod();
        *dut = Site2ModDut[site]->getDut();
    }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }  // array over/under flow so false.
#else
    try { 
        *mod = Site2ModDut[site]->getMod();
        *dut = Site2ModDut[site]->getDut();
	}
    catch (...) { retVal = false; }  // array over/under flow so false.
#endif // __USE_OLD_TRY_EXCEPT_METHOD__

    return retVal;
}


bool siteControl::_actTestSite(int mod, int dut)
{

    bool b = false;

#if __USE_OLD_TRY_EXCEPT_METHOD__
    __try { b = ModDut2Site[mod][dut]->testerActive(true); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }  // array over/under flow so false.
#else
    try { b = ModDut2Site[mod][dut]->testerActive(true); }
    catch (...) { b = false; }  // array over/under flow so false.
#endif // __USE_OLD_TRY_EXCEPT_METHOD__

	return b;
}

bool siteControl::ActivateTesterSite(int mod, int dut)
{

    bool b = false;
	int i;

	if (_serializeDutTest) {
		bool bb;
		for (i = 0; i < _serDutCount; i++) {
			bb = _actTestSite(mod, i);
			if (bb) b = true;
		}
	}
	else {
		b = _actTestSite(mod, dut);
		if (b && (_dutRatio == 2)) b = _actTestSite(mod+128, dut);
	}


    return b;
}

bool siteControl::ActivateTesterSite(int site)
{

    bool b;

#if __USE_OLD_TRY_EXCEPT_METHOD__
    __try { b = Site2ModDut[site]->testerActive(true); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }  // array over/under flow so false.
#else
    try { b = Site2ModDut[site]->testerActive(true); }
    catch (...) { b = false; }  // array over/under flow so false.
#endif // __USE_OLD_TRY_EXCEPT_METHOD__

    return b;

}

bool siteControl::isActive(int site)
{

    bool b;

#ifdef __USE_OLD_TRY_EXCEPT_METHOD__
    __try { b = Site2ModDut[site]->isActive(); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }  // array over/under flow so false.
#else
    try { b = Site2ModDut[site]->isActive(); }
    catch (...) { b = false; }  // array over/under flow so false.
#endif // __USE_OLD_TRY_EXCEPT_METHOD__

    return b;

}

bool siteControl::isActive(int mod, int dut)
{

    bool b;

#ifdef __USE_OLD_TRY_EXCEPT_METHOD__
    __try { b = ModDut2Site[mod][dut]->isActive(); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }  // array over/under flow so false.
#else
    try { b = ModDut2Site[mod][dut]->isActive(); }
    catch (...) { b = false; }  // array over/under flow so false.
#endif // __USE_OLD_TRY_EXCEPT_METHOD__

    return b;

}

bool siteControl::equipSite2testerSite(int eSite, int *tSite)
{

	bool b = true;
#ifdef __USE_OLD_TRY_EXCEPT_METHOD__
    __try { *tSite = Site2ModDut[eSite]->testerTransSite(); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }  // array over/under flow so false.
#else
    try { *tSite = Site2ModDut[eSite]->testerTransSite(); }
    catch (...) { b = false; }  // array over/under flow so false.
#endif // __USE_OLD_TRY_EXCEPT_METHOD__

    return b;
}


bool siteControl::testerSmfSites(void)
{
	if (refSite->get_numTesterDuts()) return true;
	else return false;
}


bool siteControl::_isActive(int s)
{
    bool r;

#ifdef __USE_OLD_TRY_EXCEPT_METHOD__
    __try { r = Site2ModDut[s]->updateActive(); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }  // array over/under flow so false.
#else
    try { r = Site2ModDut[s]->updateActive(); }
    catch (...) { r = false; }  // array over/under flow so false.
#endif // __USE_OLD_TRY_EXCEPT_METHOD__

    return r;
}

int siteControl::getActiveCount(void)
{
    _activeCount = 0;

    int i;

    for (i = 0; i < _maxSites; i++) {
        if (_isActive(i)) _activeCount++;
    }
    return _activeCount;
}

int  siteControl::setNumEquipSites(int numSites)
{

    if (numSites < 0) return 0;

    _numEquipSites = numSites;

    return _numEquipSites;

}

void siteControl::setBinModifier(int hbm, int sbm)
{
    _hbModVal = hbm;
    _sbModVal = sbm;
}

void siteControl::setBinModSync(void)
{
    _sbModVal = _hbModVal;
}


bool siteControl::setXYtranslation(int site, int x, int y)
{

	bool b = true;
#ifdef __USE_OLD_TRY_EXCEPT_METHOD__
    __try { Site2ModDut[site]->XYtrans(x, y); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }  // array over/under flow so false.
#else
    try { Site2ModDut[site]->XYtrans(x, y); }
    catch (...) { b = false; }  // array over/under flow so false.
#endif // __USE_OLD_TRY_EXCEPT_METHOD__

    return b;
}

bool siteControl::getXYtranslation(int site, int *x, int *y)
{
    *x = 0;
    *y = 0;
	bool b = true;
	_siteStatus_ *sStat = NULL;


#ifdef __USE_OLD_TRY_EXCEPT_METHOD__
    __try { 
		sStat = Site2ModDut[site];
		if (_dutRatio == 2) {
			if (!sStat->inTest()) {
				int mod = sStat->getMod();
				int dut = sStat->getDut();
				sStat = ModDut2Site[mod+128][dut];
			}
		}
		sStat->XYtrans(x, y); 
	}
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }  // array over/under flow so false.
#else
    try { Site2ModDut[site]->XYtrans(x, y); }
    catch (...) { b = false; }  // array over/under flow so false.
#endif // __USE_OLD_TRY_EXCEPT_METHOD__

    return b;
}

bool siteControl::getXYtranslation(int mod, int dut, int *x, int *y)
{
	int whichMod = mod;
	_siteStatus_ *sStat = NULL;

    *x = 0;
    *y = 0;

	if (_serializeDutTest) { // Special case, here the site is the mod so need to allow for this
		dut = serDuts[mod];
	}

	bool b = true;

#ifdef __USE_OLD_TRY_EXCEPT_METHOD__
    __try { 
		sStat = ModDut2Site[mod][dut];
		if (_dutRatio == 2) {
			if (!sStat->inTest()) {
				sStat = ModDut2Site[mod+128][dut];
			}
		}
		sStat->XYtrans(x, y); 
	}
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }  // array over/under flow so false.
#else
    try { ModDut2Site[mod][dut]->XYtrans(x, y); }
    catch (...) { b = false; }  // array over/under flow so false.
#endif // __USE_OLD_TRY_EXCEPT_METHOD__

    return b;
}


bool siteControl::clearActiveTestSites(void)
{
	
	int i;

	for (i=0; i < _numEquipSites; i++) activeTestSites[i] = 0;
	
	return true;
}


bool siteControl::activateEquipSite(int s)
{
    bool r;

    if (_sitesOneBased) s += 1;

#ifdef __USE_OLD_TRY_EXCEPT_METHOD__
    __try { r = Site2ModDut[s]->equipActive(true); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }  // array over/under flow so false.
#else
    try { r = Site2ModDut[s]->equipActive(true); }
    catch (...) { return false; }  // array over/under flow so false.
#endif // __USE_OLD_TRY_EXCEPT_METHOD__

    if (r) {
#ifdef __USE_OLD_TRY_EXCEPT_METHOD__
        __try { r = Site2ModDut[s]->startTest(); }
        __except (EXCEPTION_EXECUTE_HANDLER) { return false; }  // array over/under flow so false.
#else
        try { r = Site2ModDut[s]->startTest(); }
        catch (...) { return false; }  // array over/under flow so false.
#endif // __USE_OLD_TRY_EXCEPT_METHOD__

    }

    if (r) activeTestSites[s] = 1;
    else activeTestSites[s] = 0;

    if (_serializeDutTest) { // Mark the serDuts array
        // As the Site2ModDut test has been completed, there is no need for the next try.
        int m = 0, d = 0;
#ifdef __USE_OLD_TRY_EXCEPT_METHOD__
        __try { m = Site2ModDut[s]->getMod(); }
        __except (EXCEPTION_EXECUTE_HANDLER) { return false; }  // array over/under flow so false.

        __try { d = Site2ModDut[s]->getDut(); }
        __except (EXCEPTION_EXECUTE_HANDLER) { return false; }  // array over/under flow so false.
#else
        try { m = Site2ModDut[s]->getMod(); }
        catch (...) { return false; }  // array over/under flow so false.

        try { d = Site2ModDut[s]->getDut(); }
        catch (...) { return false; }  // array over/under flow so false.
#endif

		if (d < serDuts[m]) serDuts[m] = d;
	}

    return r;
}

bool siteControl::endTest(int mod, int dut, int pf, int hb, int sb)
{
    static bool b;
    static int s;
	_siteStatus_ *sStat = NULL;

	if (_serializeDutTest) {
        if (serDuts[mod] >= _maxDutsPerMod) {
            serDuts[mod] = _maxDutsPerMod; // Disable for sure.
            return false; // bad site
        }
        else { // A testable site
            dut = serDuts[mod];
            // set serDuts to next in sequence.
            int d = dut+1;
            serDuts[mod] = _maxDutsPerMod; // Turn off before check
            for (; d < _maxDutsPerMod; d++) {
                if ((s = _intGetSite(mod, d)) > -1) { // Have another dut in sequence
					if (isActive(s)) {
                        serDuts[mod] = d;
                        break; // Stop checking
					}
                }
            }
            if (serDuts[mod] == _maxDutsPerMod) {
                _serModCompleted = true;
                _serModDone = mod;
            }
        }
	}

#ifdef __USE_OLD_TRY_EXCEPT_METHOD__
    __try { 
		sStat = ModDut2Site[mod][dut];
		if (sStat->inTest()) b = sStat->endTest();
		else if (_dutRatio == 2) {
			sStat = ModDut2Site[mod+128][dut];
			b = sStat->endTest();
		}
		else b = false;
	}
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }  // array over/under flow so false.
#else
    try { b = ModDut2Site[mod][dut]->endTest(); }
    catch (...) { b = false; }  // array over/under flow so false.
#endif

    if (!b) return b;

	s = sStat->getSite();

    isPass[s] = pf;
    hardBin[s] = hb + _hbModVal;
    softBin[s] = sb + _sbModVal;

    if (refSite->getDutsTesting()) return false; // Still in test
    else return true;
}

bool siteControl::modFinishedTest(int *mod)
{
	bool b = _serModCompleted;

	_serModCompleted = false;

	if (b && mod) *mod = _serModDone;

	return b;
}


bool siteControl::isTesting(void)
{
    if (!refSite->getDutsTesting()) return false; // No sites testing
    return true;
}

bool siteControl::inTest(int site)
{
    bool b;
#ifdef __USE_OLD_TRY_EXCEPT_METHOD__
    __try { b = Site2ModDut[site]->inTest(); }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }  // array over/under flow so false.
#else
    try { b = Site2ModDut[site]->inTest(); }
    catch (...) { b = false; }  // array over/under flow so false.
#endif

    
	return b;
}

void siteControl::forceEndAllTests(int hb, int sb)
{
    if (!refSite->getDutsTesting()) return; // No sites testing

    int i;

    for (i = 0; i < _maxSites; i++) {
        if (inTest(i)) {
            Site2ModDut[i]->endTest(); // No need for __try here as inTest will already check this.
            isPass[i] = 0;
            hardBin[i] = hb; // No translation here
            softBin[i] = sb; // No translation here
        }
    }
}


int  siteControl::getNumTesterSites(void)
{
    return refSite->get_numTesterDuts();
}

int  siteControl::getNumMods(void)
{
	return 1; // Need to implement
}


int  siteControl::getNumDutsPerMods(void)
{
	if (_serializeDutTest) return _serDutCount;
	else return _DutsPerMod;
}


/******************************************************************************\
\******************************************************************************/

bool siteControl::checkRatioSwitch(unsigned int module, unsigned int& nextModule)
{
	if (_dutRatio != 2) return false;

	nextModule = module + 128;
	return  refSite->checkRatio(module, nextModule);
}

bool siteControl::setRatioModIsTesting(unsigned int whichMod)
{
	if (_dutRatio != 2) return false;


	return refSite->ratioModTesting(whichMod);
}


bool siteControl::getTesterRatioOffset(unsigned int& maskOffset)
{
	if (_dutRatio != 2) return false;
	// mod 256, dut zero

	maskOffset = 256 * getNumDutsPerMods();

	return true;
}

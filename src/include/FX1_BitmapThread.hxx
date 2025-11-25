#ifndef FX1_BITMAPTHREAD_HXX
#define FX1_BITMAPTHREAD_HXX

#include <etic/EVe_BitMap.hxx>

// Status return values
static const int status_ok              = 0;       // all is well
static const int status_param_err       = -1;      // bad parameter
static const int status_no_active_sites = -2;      // all sites disabled
static const int status_mem_corrupt     = -3;      // regcap memory is corrupt

// The bitmap processing function, called directly from the main thread.
// The return type is now int rather than void *
extern "C" int _RegCapBitMapThread(void * _cfg, bool reportErrors);

// The structure passed to the processing thread
struct EV_BitMapProcessInfo {
    EV_BitMapProcessInfo(EVe_BitMap * pBM, ev_VMBitMap & rBM, unsigned32 * pCache, unsigned32 uSz, int iSel, EV_RegCapToPECLookup * pR2P, EV_PECLookups * pPL);
    ~EV_BitMapProcessInfo();
    EVe_BitMap           * BmPtr;          // Pointer to the BitMap object
    ev_VMBitMap          & BM;             // The BitMap object
    unsigned32           * RegCapCache;    // Pointer to a RegCap buffer packed into unsigned32's
    unsigned32             BufSz;          // The size of the regcap buffer in bytes
    int                    RcDcmpSel;      // Selector for the RegCap width specific state machine
    EV_RegCapToPECLookup * Rc2PecLookup;   // Site & pin from PEC channel
    EV_PECLookups        * PecLookup;      // PEC channel from RegCap pin
};

inline EV_BitMapProcessInfo::
EV_BitMapProcessInfo(
		     EVe_BitMap * pBM, 
		     ev_VMBitMap & rBM, 
		     unsigned32 * pCache, 
		     unsigned32 uSz, 
		     int iSel, 
		     EV_RegCapToPECLookup * pR2P, 
		     EV_PECLookups * pPL) : 
    BmPtr(pBM),
    BM(rBM),
    RegCapCache(pCache),
    BufSz(uSz),
    RcDcmpSel(iSel),
    Rc2PecLookup(pR2P),
    PecLookup(pPL) {};

inline EV_BitMapProcessInfo::
~EV_BitMapProcessInfo() {};

// A RegCap fail record including FLOG (sca_num) and fail data mask
typedef struct
{
    unsigned32 sca_num;
    unsigned32 fail_data;
} EV_DTable;

// A simple class to automatically delete new'ed data when an instance goes out of scope
class RegCapCache {
private:
    unsigned32 * buf;
public:
    RegCapCache(void) : buf(NULL)   {   }
    ~RegCapCache()                  { if(NULL != buf) delete [] buf; };
    void Init(unsigned32 size)      { if(NULL != buf) delete [] buf; buf = new unsigned32[size]; };
    unsigned32 * Ptr(void)          { return buf; };
};

#endif  // #ifndef FX1_BITMAPTHREAD_HXX



















#ifndef FXREGCACHE_H
#define FXREGCACHE_H

#include <Pgid.hxx>

#define NO_REGISTER_NAMES_INCLUDES
#undef NO_REGISTER_NAMES_INCLUDES

typedef void (*WRITE_REG_FUNC) (reg_names name, const EV_Pgid& pgid, int32 data);
typedef ev_multi_int32 (*READ_REG_FUNC) (reg_names name, const EV_Pgid& pgid);

class RegCacheRec {
public:
    int32 data;
    EV_Pgid accessAddr;

    RegCacheRec(const EV_Pgid& a_accessAddr, int32 a_data = 0) : accessAddr(a_accessAddr), data(a_data) {}    
};

class RegCache {
public:
    RegCache(reg_names reg_name, int format, bool readDataOnInit = false);
    ~RegCache();

	void SetWriteRegisterCallback(WRITE_REG_FUNC writeRegCallback) {m_writeRegCallback = writeRegCallback;}
	void SetReadRegisterCallback(READ_REG_FUNC readRegCallback) {m_readRegCallback = readRegCallback;}

protected:
    reg_names m_name;
    int m_format;
    int m_size;
    bool m_readDataOnInit;
    RegCacheRec **m_cache;

    int ChanToSlot(int chan);


	// functions for unit tests and debugging
	WRITE_REG_FUNC m_writeRegCallback;
	READ_REG_FUNC m_readRegCallback;

};

class RegWriteCache: public RegCache {
public:
    RegWriteCache(reg_names reg_name, int format, bool readModifyWrite = false) 
		: RegCache(reg_name, format, readModifyWrite) {}
};

class RegReadCache: public RegCache {
public:
    RegReadCache(reg_names reg_name, int format) 
		: RegCache(reg_name, format, true) {}

};

class SegmentRegReadCache: public RegReadCache {
public:
    SegmentRegReadCache(reg_names reg_name);
protected:

};

#ifdef UNSUED_CODE
// inline definitions
inline int32& RegCache::data(int chan)
{
    return cacheRec(chan).data;
}

inline EV_Pgid& RegCache::accessAddr(int chan)
{
    return cacheRec(chan).accessAddr;
}
#endif // UNSUED_CODE

inline int RegCache::ChanToSlot(int chan)
{
    return chan / m_format;
}
#endif //FXREGCACHE_H

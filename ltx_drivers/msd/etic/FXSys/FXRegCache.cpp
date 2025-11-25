#include "FXRegCache.h"

#include <string.h>
#include <FXConst.h>

RegCache::RegCache(reg_names reg_name, int format, bool readDataOnInit)
    : m_name(reg_name), m_format(format), m_readDataOnInit(readDataOnInit), 
	  m_writeRegCallback(NULL), m_readRegCallback(NULL) 
{
    m_size = Num_MSD_Pins / m_format;
    if (m_size < 1) 
        m_size = 1;

    m_cache = new RegCacheRec*[m_size];
    memset(m_cache, 0, sizeof(RegCacheRec*) * m_size);
}


RegCache::~RegCache()
{
    for (int i = 0; i < m_size; i++) 
        if (m_cache[i]) 
            delete m_cache[i];
        
    delete[] m_cache;
}


SegmentRegReadCache::SegmentRegReadCache(reg_names reg_name)
    : RegReadCache(reg_name, Num_MSD_Pins / MSD_MAX_SEGMENT_COUNT)
{

}

#include "CSCMultiWaveMemoryInfo.h"

/**
 * constructor
 *
 * @param name       name of memory area
 * @param length     length of memory area (in address count)
 * @param address    start address  of memory area
 * @param hash       hash string
 * @param hashSet    true if hash is set
 *
 */

CSCMultiWaveMemoryInfo::CSCMultiWaveMemoryInfo(std::string name,unsigned int length,unsigned int address,std::string hash,bool hashSet)
{
	m_name		= name;
	m_length	= length;
	m_address	= address;
	m_hash		= hash;
	m_hashSet   = hashSet;
}

/**
 * destructor
 *
 */

CSCMultiWaveMemoryInfo::~CSCMultiWaveMemoryInfo()
{
}


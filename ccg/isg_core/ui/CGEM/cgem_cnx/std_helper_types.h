#ifndef _STD_HELPER_TYPES_INCLUDED_

#include <map>
#include <vector>
#include <list>
#include <string>

typedef std::map<std::string, int, std::less<std::string> >	Str2Int;
typedef std::map<std::string, unsigned int, std::less<std::string> >	Str2uInt;
typedef std::map<int, std::string>	Int2Str;
typedef std::map<unsigned int, std::string>	uInt2Str;
typedef std::map<unsigned int, unsigned int, std::less<unsigned int> >	uInt2uInt;
typedef std::list<unsigned int> uIntList; 
typedef std::vector<unsigned int> uIntVec;
typedef std::map<unsigned int, uIntVec * >	uInt2puIntVec;
typedef std::map<unsigned int, uIntVec>	uInt2uIntVec;

// template helper functions for maps.
template <typename T> 
inline bool getConstMapElement(const T &curMap, const typename T::key_type &key, typename T::mapped_type &ret)
{
	typename T::const_iterator iter;
	if ((iter = curMap.find(key)) == curMap.end()) {
		return false; // did not find element.
	}
	else ret = iter->second;
	return true;
}

template <typename T> 
inline bool getVecElement(const T &curVec, const long key, typename T::value_type &ret)
{
	if (key < curVec.size()) {
		ret = curVec[key];
		return true;
	}
	return false;
}

template <typename T> 
inline bool getMapElement(const T &curMap, const typename T::key_type &key, typename T::mapped_type &ret)
{
	typename T::iterator iter;
	if ((iter = curMap.find(key)) == curMap.end()) {
		return false; // did not find element.
	}
	else ret = iter->second;
	return true;
}



class simpleMutex {
private:
	HANDLE        m_mutex;
	bool          m_haveMutex;

public:
	simpleMutex(void) { m_mutex = NULL; m_haveMutex = false; }
	simpleMutex(const char *name) { m_haveMutex = ((m_mutex = CreateMutex(NULL, FALSE, name)) != NULL); }

	~simpleMutex()	{ if (m_haveMutex) CloseHandle(m_mutex); m_haveMutex = false; } 

	inline void create(const char *name)  { 
			if (m_haveMutex) CloseHandle(m_mutex);
			m_haveMutex = ((m_mutex = CreateMutex(NULL, FALSE, name)) != NULL);
	}
	inline void access(void)  { WaitForSingleObject(m_mutex, INFINITE);}
	inline void release(void) { ReleaseMutex(m_mutex);}
};



#define _STD_HELPER_TYPES_INCLUDED_
#endif // _STD_HELPER_TYPES_INCLUDED_

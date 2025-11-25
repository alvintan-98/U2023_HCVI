#ifndef _KTYPE_64_H
#define _KTYPE_64_H

#define UCONST64(v)  v##ULL

#if defined(_MSC_VER)
	typedef unsigned __int64 uint64_t;
#elif defined(DIAMOND_LINUX)
#include <stdint.h> //contains declaration for uint64_t
#endif

typedef uint64_t UINT64; //cko for Linux and window

#endif

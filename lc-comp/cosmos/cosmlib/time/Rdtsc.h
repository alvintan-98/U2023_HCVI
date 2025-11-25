#include <stdint.h>

inline uint64_t rdtscLtxc()
{
#ifdef __x86_64__
	union
	{
		uint64_t whole;
		uint32_t parts[2];
	} ret;

	asm volatile("rdtsc" : "=a"(ret.parts[0]), "=d"(ret.parts[1]));
	return ret.whole;
#else
    uint64_t ret;
    asm volatile("rdtsc" : "=A"(ret));
    return ret;
#endif
}


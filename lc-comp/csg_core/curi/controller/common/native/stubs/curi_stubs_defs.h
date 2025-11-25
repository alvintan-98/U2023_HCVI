#if __x86_64__
#include<stdint.h>
typedef int32_t CURI_LONG;
typedef uint32_t CURI_ULONG;
#else
typedef long CURI_LONG;
typedef unsigned long CURI_ULONG;
#endif

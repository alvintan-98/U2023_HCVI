#ifndef INC_MS_DEFS
#define INC_MS_DEFS


//////////////////////////////////////////////////////////////////////////////////////////////////
// Microsoft Definitions
#define max(a,b)            (((a) > (b)) ? (a) : (b))
#define min(a,b)            (((a) < (b)) ? (a) : (b))

#ifndef BOOL
typedef int            BOOL;   
#endif

#ifndef UINT
typedef unsigned int   UINT;
#endif

#ifndef DWORD
typedef unsigned long  DWORD;
#endif

#ifndef FALSE
#define FALSE   0
#endif

#ifndef TRUE 
#define TRUE    1
#endif

#ifndef NULL
#define NULL    0
#endif

#ifndef BYTE 
#define BYTE unsigned char
#endif

/*
#ifndef BYTE 
#define BYTE unsigned char
#endif

#ifndef WORD
#define WORD unsigned short
#endif

#ifndef DWORD
#define DWORD unsigned long
#endif

#ifndef ASSERT

#endif  */
//////////////////////////////////////////////////////////////////////////////////////////////////


#endif



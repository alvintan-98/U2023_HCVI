//

#ifndef __defines_h__
#define __defines_h__

#pragma warning( disable : 4067 )  


#ifndef _tstrcmp(x,y)
  #define _tstrcmp(x,y) strcmp(x,y)
#endif

#ifndef _tstrcpy(d,s)
  #define _tstrcpy(d,s) strcpy(d,s)
#endif

#ifndef _tstrlen(x)
  #define _tstrlen(x) strlen(x)
#endif

#ifndef _tstrncpy(d,s,x)
  #define _tstrncpy(d,s,x) strncpy(d,s,x)
#endif

#ifndef _tstrstr(s,d)
  #define _tstrstr(s,d) strstr(s,d)
#endif
#ifndef _ttof(x)
  #define _ttof(x) atof(x)
#endif

#ifndef _ttoi(x)
  #define _ttoi(x) atoi(x)
#endif

#ifndef _ttolower(x)
  #define _ttolower(x) tolower(x)
#endif

#ifndef _ttoupper(x)
  #define _ttoupper(x) toupper(x)
#endif

#endif //__defines_h__

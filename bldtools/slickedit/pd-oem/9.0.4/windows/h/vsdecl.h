#ifndef VSDECL_H
#define VSDECL_H

#undef EXTERN_C
#undef EXTERN_C_BEGIN
#undef EXTERN_C_END
#undef VSDEFAULT
#undef VSREF

#if __cplusplus
   #define EXTERN_C extern "C"
   #define EXTERN_C_BEGIN extern "C" {
   #define EXTERN_C_END }
   #define VSDEFAULT(a) =a
   #define VSREF(a) &a
#else
   #define EXTERN_C extern
   #define EXTERN_C_BEGIN
   #define EXTERN_C_END
   #define VSDEFAULT(a)
   #define VSREF(a) *a
#endif

#if defined(WIN32)
   #define VSAPI  __stdcall
   #define VSUNIX  0
   #define VSOS2   0
   #define VSNT    1
#else
   #define VSAPI
   #define VSUNIX  1
   #define VSOS2   0
   #define VSNT    0
   #if defined(S390APP)
      #undef EXTERN_C
      #undef EXTERN_C_BEGIN
      #undef EXTERN_C_END
      #define EXTERN_C
      #define EXTERN_C_BEGIN
      #define EXTERN_C_END
   #endif
   #ifndef stricmp
      #define stricmp  strcasecmp
      #define strnicmp strncasecmp
   #endif
#endif

#define VSMAXLSTR  1024

/* IF lstr.h was not included */
#ifndef VSLSTR_DEFINED
#define VSLSTR_DEFINED
#ifndef lstr_t
  typedef struct {
     int len;
     unsigned char str[VSMAXLSTR];
  } VSLSTR, *VSPLSTR;
#endif
#endif // VSLSTR_DEFINED

#define VSNOXLATDLLNAMES
#ifndef VSSTATIC
   #define VSSTATIC static
#endif

#define HVAR   int
#define VSHVAR  int
#define VSHREFVAR VSHVAR
#define VSHREFINT VSHREFVAR
#define VSHREFSTR VSHREFVAR
//typedef void *VSPVOID;
//typedef char *VSPSZ;
#define VSPVOID void *
#define VSPSZ const char *

#endif // VSDECL_H

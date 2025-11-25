
#ifndef PRINTMACROS_
#define PRINTMACROS_

#if defined(LONG_MAX) && (LONG_MAX > 0x7FFFFFFFL)
  #define _PERCD "%d"
  #define _PERCLD "%ld"
  #define _PERCU "%u"
  #define _PERCUD "%ud"
  #define _PERC1U "%1u"
  #define _PERCX "%x"
  #define _PERCLX "%lx"
#else
  #define _PERCD "%ld"
  #define _PERCLD "%lld"
  #define _PERCU "%lu"
  #define _PERCUD "%lud"
  #define _PERC1U "%1lu"
  #define _PERCX "%lx"
  #define _PERCLX "%llx"
#endif

#endif //PRINTMACROS_

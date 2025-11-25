
#ifdef WIN32
#ifdef IDRIVERS_EXPORTS
#define IDRIVERS_API __declspec(dllexport)
#else
#define IDRIVERS_API __declspec(dllimport)
#endif
#else
#define IDRIVERS_API
#endif

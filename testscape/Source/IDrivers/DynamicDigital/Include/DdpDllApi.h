#ifndef DDP_DLLAPI_H
#define DDP_DLLAPI_H

#ifdef WIN32
#if defined(DDPDLL_EXPORTS)
#define DDPDLL_API __declspec(dllexport)
#elif defined(DDPDLL_IDRIVER)
#define DDPDLL_API __declspec(dllexport)
#else 
#define DDPDLL_API __declspec(dllimport)
#endif
#else
#define DDPDLL_API
#endif

#endif


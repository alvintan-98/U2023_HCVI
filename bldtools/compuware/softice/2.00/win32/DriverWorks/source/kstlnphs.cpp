// kstlnphs.cpp - STL: default data object for non-paged heap size initializer ( data only )
//
// This data object is normally declared and instantiated in the driver, but if the driver
// writer elects to use the default value, this will be taken from the library.

#if (_MSC_VER >= 1200)	// STL support available in MSVC 6.xx and higher

#include <diswarn.h>

#ifndef NDIS_MINIPORT_DRIVER

extern "C" {
#if ( NTVERSION=='WDM' )
#include <wdm.h>
#else
#include <ntddk.h>
#endif
}

#else

#include <kndis.h>

#endif	// NDIS_MINIPORT_DRIVER

#include <kstl.h>

size_t stl_traits::non_paged_heap_size = 32768;

#endif //(_MSC_VER >= 1200)
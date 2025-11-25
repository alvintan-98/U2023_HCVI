/*

Copyright © 1999, 2002 Rogue Wave Software Inc.

This files restores the warning level to the saved value (saved by 
including stwarn.h)


For information on fixing the warnings with STL please refer to the
following web page

http://www.dinkumware.com/libcppvc.html

DJ	10/20/00

--*/
#ifndef __STING_NO_DISABLE_STLWARN__

#if _MSC_VER >= 1200
// restore the saved warning state
#pragma warning(pop)
#endif //_MSC_VER >= 1200

#endif //!__STING_NO_DISABLE_STLWARN__ 

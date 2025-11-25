/*

Copyright © 1999, 2002 Rogue Wave Software Inc.

This files sets the compiler warning level to 3 to turn off a few STL
related warnings. 

Warning C4786 may still be seen. Please refer to the following MSDN article
for more information.

Q167355 BUG: C4786 Warning Is Not Disabled with #pragma Warning 

For information on fixing these warnings with STL please refer to the
following web page

http://www.dinkumware.com/libcppvc.html

Please note that if you include this file you should then include 
"stwarnp.h" after you are done with #include statements for the STL
headers. We do this for all our library headers that use this header.

DJ	10/20/00

--*/
#ifndef __STING_NO_DISABLE_STLWARN__

#if _MSC_VER >= 1200

#pragma warning(push, 3)

#pragma warning(disable: 4018)
#pragma warning(disable: 4146)
#pragma warning(disable: 4786)

#endif //_MSC_VER >= 1200
#endif //!__STING_NO_DISABLE_STLWARN__

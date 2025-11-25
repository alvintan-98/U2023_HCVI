/* this file includes appropriate iostreams header files based 
   on the current compiler.
   This was done to insulate EnVision from the "classic" vs "std" iostreams
   issue, since it is built with both.  (classic for WS4.2, WS6.2, and std for GCC)
*/

#ifndef EV_IOSTREAMS_HXX
#define EV_IOSTREAMS_HXX

#include <iostream>
#include <fstream>
#include <iomanip>

#endif

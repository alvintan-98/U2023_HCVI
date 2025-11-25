// Standard definitions
// rrvt 1/28/02


#ifndef dcvStd_hxx
#define dcvStd_hxx


#define pathSepChar '/'
#define pathSepStg  "/"


// Environment varible PATH has multiple paths separated by one of the following characters

#define envPathSepStg  ": "

typedef unsigned char Byte;                                 // 8 bits


// A really long loop

#define forever for (;;)


// Return the number of elements in a STATIC array.  Does not work on dynamically (i.e. new)
// arrays!

#define no_elements(a) (sizeof(a) / sizeof(a[0]))

#endif


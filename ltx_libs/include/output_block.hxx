#ifdef CLASS_DOC 
 
NAME  OUTPUT_BLOCK
    
 
BASE CLASS 
    none

SYNOPSIS 

    OUTPUT_BLOCK (LWORD sz, LWORD addr) 
    LWORD       oblk_size() 
    VOID        oblk_size (LWORD sz) 
    LWORD       xaddr()
    VOID        xaddr (LWORD addr)
    VOID        print(STRM &strm);

DATA TYPES 

DESCRIPTION

    Output blocks are a basic storage class for the information that describes
    output blocks within synchromaster patterns.  The same class is used 
    regardless of the type of output block needed.  The two basic pieces
    of information required are the size of the block, and the location
    in memory.
   
    Currently the only place that the output block class is used is within
    input blocks.


METHODS 

    OUTPUT_BLOCK (LWORD sz, LWORD addr) 

        Create an output block with the specified values.

    INPUT_BLOCK (const INPUT_BLOCK &ob)

        Copy constructor.

    LWORD       oblk_size() 

        Returns the size of the output block.

    VOID        oblk_size (LWORD sz) 

        Sets the size of the output block.

    LWORD       xaddr()

        Returns the address of the output block.

    VOID        xaddr (LWORD addr)

        Sets the address of the output block.

    VOID        print(STRM &strm);

        Prints a textual description of the output block and its values.


EXAMPLES 

SEE ALSO 

KEYWORDS 
 
NOTES 

REVISION HISTORY 

 *  09-02-94    Ken     Fixed Sun Alignment problems
    02-11-92    Ken     Updated & corrected the documentation
    11-Sep-91   Ken     Added print method to output block

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif // CLASS_DOC

#ifndef OUTPUTBLKHXX 
#define OUTPUTBLKHXX
#include <util/ltx_trans_path.h>
#include "include/align.hxx"
//#include "include/lbl_term.hxx"
//#include "include/pat_info.hxx"


// 
//  Output Block Class 
//
//      This class defines the size of the return data from the dsp56k function calls.
//      The output block index is part of the input block for the functions which 
//      return data.
// 
class OUTPUT_BLOCK
    { 
    LWORD       size;               // The size of the block.
    LWORD       xaddress;           // Address in DSP56K-land of the block.

public: 
    OUTPUT_BLOCK (LWORD sz, LWORD addr) 
                    { xaddress = addr; size = sz; }

    OUTPUT_BLOCK (const OUTPUT_BLOCK &ob)
                {
                size = ob.size;
                xaddress = ob.xaddress;
                }

    LWORD       oblk_size() 
                    {
                    LWORD ltmp = alignGetLong((LWORD *)&size);
                    return (ltmp);
                    } 
    VOID        oblk_size (LWORD sz) 
                    { alignAssignLong((LWORD *)&size, sz); }
    LWORD       xaddr()
                    {
                    LWORD ltmp = alignGetLong((LWORD *)&xaddress);
                    return (ltmp);
                    } 
 
    VOID        xaddr (LWORD addr)
                    { alignAssignLong((LWORD *)&xaddress, addr); }
    VOID        print(STRM &strm);
    };            



#endif  // OUTPUTBLKHXX

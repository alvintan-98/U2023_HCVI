
/*
    Module:  EVf_FlexHeader.cxx
    Author:  Ed McLaughlin
      Date:  Feb. 5, 1993

   Purpose:

    This module contains the implementation of the EVf_FlexHeader class
    methods. The protocol definitions are found in dev/EV_FlexHeader.h.
    This class is used only within the Flexfile utility.

    All FlexFiles have a short array, header[], at the front of the file.
    The first 4 words are a 'code' used to identify a file as a FlexFile.
    Do not alter the contents of the header[].

    Because of the presence of the Fixed Header record at the front of all
    Flexfiles, no data section will ever be at offset zero.  This fact is
    relied on.

    This is an int pad[10].  It is intended that the header size is stable.
    If new requirement are added to the Flexfile utility, this pad area
    can be used.  Its only function is for future growth.


    5/14/97 GLT removed unused code and modified to support file compression

*/

#include <string.h>
#include <time.h>
#include "EV_FlexFile.h"
#include <ev_ns.hxx>

/*                             ASCII:    e n V i     s i o n   */
const unsigned int fixed_header[4] = {0x656e5669, 0x73696f6e, 0xfedcba98, 0x76543210};

//-----------------------------------------------------------------------------
//    Constructor.  Initialize all object data.
//-----------------------------------------------------------------------------
EVf_FlexHeader:: EVf_FlexHeader (EVf_WriteMode wr_mode, 
				 std::shared_ptr<std::iostream> fp, 
				 EVf_FlexFile* ff,
				 EVf_FileArch filearch,
				 int checkrev,
                                 int majorRev,
                                 int minorRev):
  EVf_Section(EVf_FileHeader_ID, fp, ff, wr_mode),
  toc_offset (0), 
  free_offset (0),
  file_arch(filearch),
  check_rev(checkrev),
  majorRevision(majorRev),
  minorRevision(minorRev)
{
  
  int size = sizeof pad / sizeof pad[0];
  
  int index = 0;
  for (index = 0; index < size; index++)
    pad[index] = 0xffffffff;
  size = sizeof (fixed_header) / sizeof (int);
  for (index = 0; index < size; index++)
    header[index] = fixed_header[index];
}

//-----------------------------------------------------------------------------
// Destructor for FlexHeader object
//-----------------------------------------------------------------------------
EVf_FlexHeader::~EVf_FlexHeader ()
{
}

//-----------------------------------------------------------------------------
// Check the Header to make sure this is the correct type of file.
//-----------------------------------------------------------------------------
int EVf_FlexHeader::
CheckHeader ()
{
    int err = strncmp ((const char *) header, (const char *) fixed_header,
                       sizeof (fixed_header));

    return err;
}

//-----------------------------------------------------------------------------
//    The DebugDump() method Displays the contents of this object.
//-----------------------------------------------------------------------------
void EVf_FlexHeader::
DebugDump (FILE * df, unsigned int /* indent */) const
{

    fprintf (df, "\n%s::DebugDump()\n", EV_NS(Id ()));
    fprintf (df, "      header: %08x %08x %08x %08x\n",
             header[0], header[1], header[2], header[3]);

    /* Show the ASCII portion of the header[] array */

    fprintf (df, "  (in ASCII): %tu     %tu\n", 
             (uintptr_t)&header[0], (uintptr_t)&header[1]); // 32_to_64_porting
    fprintf (df, "    revision: minor =  %d, minor = %d\n", 
             GetMajorRevision(), GetMinorRevision());
    fprintf (df, "  toc_offset: %08x\n",
             GetTocOffset ());
    fprintf (df, " free_offset: %08x\n",
             GetFreeOffset ());
    int n_entries = sizeof pad / sizeof pad[0];

    fprintf (df, "      pad[%d]: %08x",
	     (n_entries - 1), pad[n_entries - 1]);
    fprintf (df, "\n");
}



















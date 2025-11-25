/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.
#include <EV_FlexSection.h>

	/* Be careful changing this class. We need to know the position of the
	   Revision variable. If it changes, the EVf_REVISION_POS define needs
	   to change! */
#define EVf_REVISION_POS (sizeof (int) * 4)

class EVf_FlexHeader: public EVf_Section
{
public:
  EVf_FlexHeader(EVf_WriteMode wr_mode, 
		 std::shared_ptr<std::iostream> fp, 
		 EVf_FlexFile* ff, 
		 EVf_FileArch filearch,
		 int checkrev,
                 int majorRev,
                 int minorRev);
  ~EVf_FlexHeader();
  
  int         CheckHeader();    // return 0 if this is a real Felxfile.
  void        DebugDump(FILE* = stderr,unsigned int indent = 0) const;
  
  
  /*    Inline methods            */
  
  void        SetFreeOffset(bytes);
  void        SetTocOffset(bytes);
  bytes       GetTocOffset() const;
  bytes       GetFreeOffset() const;
  static int  GetBaseHeaderSize();
  void        EnableRevCheck () { check_rev = TRUE; }
  const char* Id() const;

  void        UpdateMajorRevision (int majorRev);
  void        UpdateMinorRevision (int minorRev);
  int         GetMajorRevision() const;
  int         GetMinorRevision() const;
  EVf_FileArch GetFileArch();

private:

  int       FlexWrite();
  int       FlexRead();
  
  // The EVf_FlexTest class is used for testing the flexfile object. 
  // it will have access to all the data members of this object so
  // it can verify propper operation of the object.
  friend class EVf_FlexTest;
  friend class EVf_FlexFile;

// This friend function is used for ART.
  friend int EVf_FlexHeaderObj_Test(int ,char**);

  unsigned     int header[4];   // 4 word constant. ("enVision" & hex digits)
  bytes        toc_offset;      // offset to the files table of contents.    
  int          toc_unused_bytes;// number of bytes unused by the MainToc
  bytes        free_offset;     // null or offset to a freelist 
  int          pad[9];          // 36 bytes for future use 
  EVf_FileArch file_arch;       // cpu archetechure this file was created for. The value of
                               // this is defined by the EVf_CpuArch enum in EV_FlexFileIO.h
  int          check_rev;
  int          majorRevision;   // major revision number 
  int          minorRevision;   // minor revision number 

};
inline void        EVf_FlexHeader::SetFreeOffset(bytes n){ free_offset = n; };
inline void        EVf_FlexHeader::SetTocOffset(bytes n) { toc_offset = n; };
inline bytes       EVf_FlexHeader::GetTocOffset()  const { return toc_offset; };
inline bytes       EVf_FlexHeader::GetFreeOffset() const { return free_offset; };
inline const char* EVf_FlexHeader::Id()            const { return "EVf_FlexHeader"; };
inline void        EVf_FlexHeader::UpdateMajorRevision (int majorRev)	{ majorRevision = majorRev; };
inline void        EVf_FlexHeader::UpdateMinorRevision (int minorRev)	{ minorRevision = minorRev; };
inline EVf_FileArch EVf_FlexHeader::GetFileArch() { return file_arch; };
inline int         EVf_FlexHeader::GetMajorRevision()   const { return majorRevision; };
inline int         EVf_FlexHeader::GetMinorRevision()   const { return minorRevision; };






















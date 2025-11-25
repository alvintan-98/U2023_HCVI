
#ifndef VectorLimit_H
#define VectorLimit_H

 /*======================================================*
  |                                                      |
  | Copyright (C) 2001, Credence Systems Corp.           |
  | 7899 Lexington Drive, Suite 201                      |
  | Colorado Springs, CO 80920                           |
  |                                                      |
  | All rights reserved.                                 |
  | The source code contained in this file is a          |
  | proprietary trade secret of Credence Systems Corp.   |
  | No part of this program may be copied,               |
  | transmitted, or duplicated by any means without      |
  | prior written approval of Credence Systems Corp.     |
  |                                                      |
  *======================================================*/

#include "RFAPILibrary.h"

#ifdef MSVC
#pragma warning( disable : 4786 )
#endif

#include "RFAPI/MeasDefs.h"
#include "RFTools/CSString.h"
#include <stdio.h>

INTERNAL_USE_FILE

class CSDataTree;
class CSTokenizer;


class VectorLimitLine
{
public:

    VectorLimitLine() { frequency=0.0; min=0.0f; max=0.0f; }
    ~VectorLimitLine();

    CSFloat64 frequency;
    CSFloat32 min;
    CSFloat32 max;
};

class RFAPI_LINKSPEC VectorLimit
{

public:

/*============================================================*
    Default Constructor
 *============================================================*/
    VectorLimit();

/*============================================================*
    Destructor
 *============================================================*/
   ~VectorLimit();

/*============================================================*
    Load a calibration file from a datatree file
    This function throws CSStatus exceptions
 *============================================================*/
    void Load(
        const CSDataTree* pLimit      // [in] the datatree to be loaded
    );

/*============================================================*
    Our entire reason for being
 *============================================================*/
    void Interpolate
    (
        CSFloat64 frequency,
        CSFloat32& min,
        CSFloat32& max
    );



private:
    VectorLimitLine* m_pLines;
    CSUInt32 m_lineCount;
};

#endif   // ifndef VectorLimit_H


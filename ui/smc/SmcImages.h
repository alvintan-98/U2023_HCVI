#pragma once

#include "wx/gdicmn.h"


//////////////////////////////////////////////////
//   Indexes of images for tree controls 

// The values are chosen to allow combinations.
// Exceptions are IMGID_NOT_RUN and IMGID_NOW_RUNNING, since these images never going
// to be combined with others. Also they are not going to appear in selection tree
// where check marks can be used.

enum teImages
{
    IMGID_NONE               =  0,    // = 0x0000
    IMGID_EXPCAL             =  1,    // = 0x0001
    IMGID_FAILED             =  2,    // = 0x0002
    IMGID_EXP_FAIL           =  3,    // = 0x0003 = IMGID_EXPCAL | IMGID_FAILED
    IMGID_ABORT              =  4,    // = 0x0004
    IMGID_EXP_ABORT          =  5,    // = 0x0005 = IMGID_EXPCAL | IMGID_ABORT
    IMGID_NOW_RUNNING        =  6,    // = This will never be combined with any other
    IMGID_VACANT1            =  7,    // = NotRun is never going to appear where check marks are used

    IMGID_CHK_SOME           =  8,    // = 8 + IMGID_NONE = 0x0010
    IMGID_EXPCAL_CHK_SOME    =  9,    // = 8 + IMGID_EXPCAL
    IMGID_FAILED_CHK_SOME    = 10,    // = 8 + IMGID_FAILED
    IMGID_EXP_FAIL_CHK_SOME  = 11,    // = 8 + IMGID_EXPCAL | IMGID_FAILED
    IMGID_ABORT_CHK_SOME     = 12,    // = 8 + IMGID_ABORT
    IMGID_EXP_ABORT_CHK_SOME = 13,    // = 8 + IMGID_EXPCAL | IMGID_ABORT | IMGID_CHK_SOME
    IMGID_VACANT2            = 14,
    IMGID_VACANT3            = 15,

    IMGID_CHK                = 16,    // = 16 + IMGID_NONE = 0x0100
    IMGID_EXPCAL_CHK         = 17,    // = 16 + IMGID_EXPCAL
    IMGID_FAILED_CHK         = 18,    // = 16 + IMGID_FAILED | IMGID_CHK
    IMGID_EXP_FAIL_CHK       = 19,    // = 16 + IMGID_EXPCAL | IMGID_FAILED
    IMGID_ABORT_CHK          = 20,    // = 16 + IMGID_ABORT
    IMGID_EXP_ABORT_CHK      = 21,    // = 16 + IMGID_EXPCAL | IMGID_ABORT
    IMGID_VACANT4            = 22,
    IMGID_VACANT5            = 23,

    IMGID_NRUN_BKPT          = 24,    // = 16 + 8 = 0x0110 = IMGID_CHK_SOME | IMGID_CHK
    IMGID_NRUN_BKPT_EXPCAL   = 25,    // = IMGID_EXPCAL | IMGID_CHK_SOME | IMGID_CHK
    IMGID_NRUN_BKPT_FAILED   = 26,    // = IMGID_FAILED | IMGID_CHK_SOME | IMGID_CHK
    IMGID_NRUN_BKPT_EXP_FAIL = 27,    // = IMGID_EXPCAL | IMGID_FAILED | IMGID_CHK_SOME | IMGID_CHK
    IMGID_NRUN_BKPT_ABORT    = 28,    // = IMGID_ABORT  | IMGID_CHK_SOME | IMGID_CHK
    IMGID_NRUN_BKPT_EXP_ABORT= 29,    // = IMGID_EXPCAL | IMGID_ABORT | IMGID_CHK_SOME | IMGID_CHK

    IMGID_MAX                = 30
};


#define IMGID_PASSED            IMGID_NONE
#define IMGID_PASSED_CHK        IMGID_CHK
#define IMGID_PASSED_CHK_SOME   IMGID_CHK_SOME
#define IMGID_NOT_RUN           IMGID_CHK_SOME    
#define IMGID_BKPT              IMGID_CHK    



// GetTreeImage() use teImages values as 'index'. Used 'unsigned int' to allow bit combinations
wxBitmap GetTreeImage(unsigned int index);
wxBitmap GetTreeImageWBox(unsigned int index);
wxBitmap GetSessionTreeImage(unsigned int index);


//////////////////////////////////////////////////
//   Indexes of 16x16 images


enum te16x16Images
{
    IMG16_NONE  = 0,
    IMG16_FAILED,
    IMG16_ABORTED,
    IMG16_CHECK,
    IMG16_MIXCHK,
    IMG16_MAX
};

#define IMG16_PASSED  IMG16_NONE

wxBitmap GetImg16x16( unsigned int index );




#ifndef CPLColor_H
#define CPLColor_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2003, Credence Systems Corp.                           |
 | 7899 Lexington Drive, Suite 201                                      |
 | Colorado Springs, CO 80920                                           |
 |                                                                      |
 | All rights reserved.                                                 |
 | The source code contained in this file is a proprietary trade secret |
 | of Credence Systems Corp. No part of this program may be copied,     |
 | transmitted, or duplicated by any means without prior written        |
 | approval of Credence Systems Corp.                                   |
 |                                                                      |
 *======================================================================*/

#include "RFToolsLibrary.h"
#include "CSTypes.h"

/*======================================================================*
    Color management class
    Color can be used as an integer with the bits used:
        (0xRRGGBBAA)
    In floating point usage, color components range from
        0.0 (none of that component), to 
        1.0 (full satuartion of that component)
        AA is alpha, or opacity (0 == transparent, 1 == opaque)
 *======================================================================*/

class RFTOOLS_LINKSPEC CPLColor
{

public:

/*======================================================================*
    Constructor
 *======================================================================*/
    CPLColor
    (
        CSFloat32 red = 0.0,        // [in] red   [0..1]
        CSFloat32 green = 0.0,      // [in] green [0..1]
        CSFloat32 blue = 0.0f,      // [in] blue  [0..1]
        CSFloat32 alpha = 1.0       // [in] alpha [0..1]
    );

/*======================================================================*
    Constructor
 *======================================================================*/
    CPLColor
    (
        CSUInt32 rgba               // [in] 0xRRGGBBAA value
    );

/*======================================================================*
    Copy Constructor
 *======================================================================*/
    CPLColor
    (
        const CPLColor& source      // [in] object to copy
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~CPLColor();

/*======================================================================*
    Assignment operator
 *======================================================================*/
    CPLColor& operator=
    (
        const CPLColor& source      // [in] object to copy
    );

/*======================================================================*
    Assignment operator
 *======================================================================*/
    CPLColor& operator=
    (
        CSUInt32 rgba               // [in] RGBA to copy
    );

/*======================================================================*
    Get the alpha component [0.0 .. 1.0]
 *======================================================================*/
    CSFloat32 GetAlpha() const;

/*======================================================================*
    Get the blue component [0.0 .. 1.0]
 *======================================================================*/
    CSFloat32 GetBlue() const;

/*======================================================================*
    Get the color as a grayscale
 *======================================================================*/
    CSFloat32 GetGray() const;

/*======================================================================*
    Get the green component [0.0 .. 1.0]
 *======================================================================*/
    CSFloat32 GetGreen() const;

/*======================================================================*
    Get the red component [0.0 .. 1.0]
 *======================================================================*/
    CSFloat32 GetRed() const;

/*======================================================================*
    Get the full color as a UInt
 *======================================================================*/
    CSUInt32  GetRGB() const;

/*======================================================================*
    Get the full color as a UInt
 *======================================================================*/
    CSUInt32  GetRGBA() const;

/*======================================================================*
    Set the alpha portion of the color
    (all other channels are left the same)
 *======================================================================*/
    void SetAlpha
    (
        CSFloat32 alpha             // [in] alpha   [0..1]
    );

/*======================================================================*
    Set the blue portion of the color
    (all other channels are left the same)
 *======================================================================*/
    void SetBlue
    (
        CSFloat32 blue              // [in] blue   [0..1]
    );

/*======================================================================*
    Set the color to a gray scale level (0=black, 1=white)
 *======================================================================*/
    void SetGray
    (
        CSFloat32 gray,             // [in] gray   [0..1]
        CSFloat32 alpha=1           // [in] alpha (opacity)
    );

/*======================================================================*
    Set the green portion of the color
    (all other channels are left the same)
 *======================================================================*/
    void SetGreen
    (
        CSFloat32 green             // [in] green   [0..1]
    );

/*======================================================================*
    Set the red portion of the color
    (all other channels are left the same)
 *======================================================================*/
    void SetRed
    (
        CSFloat32 red               // [in] red   [0..1]
    );

/*======================================================================*
    Set the color using RGBA (0xRRGGBBAA)
 *======================================================================*/
    void SetRGBA
    (
        CSUInt32 rgba               // [in] 0xRRGGBBAA value
    );

/*======================================================================*
    Set the color using separate RGBA components
 *======================================================================*/
    void SetRGBA
    (
        CSFloat32 red = 0.0,        // [in] red   [0..1]
        CSFloat32 green = 0.0,      // [in] green [0..1]
        CSFloat32 blue = 0.0f,      // [in] blue  [0..1]
        CSFloat32 alpha = 1.0       // [in] alpha [0..1]
    );

private:

    CSUInt32   m_rgba;

};

#endif   // ifndef CPLColor_H


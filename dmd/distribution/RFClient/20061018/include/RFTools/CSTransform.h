
#ifndef CSTransform_H
#define CSTransform_H

/*======================================================================*
 |                                                                      |
 | Copyright (C) 2004, Credence Systems Corp.                           |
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

#include "RFToolsLibrary.h"     // Place before all other Credence header files!
#include "RFTools/CSTypes.h"

/*======================================================================*
    4X4 Transform Matrix
 *======================================================================*/
class RFTOOLS_LINKSPEC CSTransform
{

public:

/*======================================================================*
    Default Constructor
 *======================================================================*/
    CSTransform();

/*======================================================================*
    Copy Constructor
 *======================================================================*/
    CSTransform
    (
        const CSTransform& source   // [in] object to copy
    );

/*======================================================================*
    Destructor
 *======================================================================*/
   ~CSTransform();

/*======================================================================*
    Assignment operator
 *======================================================================*/
    CSTransform& operator=
    (
        const CSTransform& source   // [in] object to copy
    );

/*======================================================================*
    Multiply
 *======================================================================*/
    CSTransform operator*
    (
        const CSTransform& source   // [in] RHS of multiply
    );

/*======================================================================*
    Normalize the matrix
    Call this after you have done many (100s) of rotations on the matrix
 *======================================================================*/
    void Normalize();

/*======================================================================*
    Rotate the specified angle about the X axis
 *======================================================================*/
    void RotateX
    (
        CSFloat64 angle_deg         // [in] angle to rotate (deg)
    );

/*======================================================================*
    Rotate the specified angle about the Y axis
 *======================================================================*/
    void RotateY
    (
        CSFloat64 angle_deg         // [in] angle to rotate (deg)
    );

/*======================================================================*
    Rotate the specified angle about the Z axis
 *======================================================================*/
    void RotateZ
    (
        CSFloat64 angle_deg         // [in] angle to rotate (deg)
    );

/*======================================================================*
    Scale the matrix
 *======================================================================*/
    void Scale
    (
        CSFloat64 scaleX,           // [in] scale factor in X
        CSFloat64 scaleY,           // [in] scale factor in Y
        CSFloat64 scaleZ            // [in] scale factor in Z
    );

/*======================================================================*
    Set to the identity matrix
 *======================================================================*/
    void SetIdentity();
    
/*======================================================================*
    Translate the matrix
 *======================================================================*/
    void Translate
    (
        CSFloat64 translateX,       // [in] translation in X
        CSFloat64 translateY,       // [in] translation in Y   
        CSFloat64 translateZ        // [in] translation in Z
    );

/*======================================================================*
    Transform a 3D vector
    inVector and outVector may be the same object
 *======================================================================*/
    void Transform
    (
        CSFloat64 inVector[3],      // [in] input vector
        CSFloat64 outVector[3]      // [out] transformed vector
    );

/*======================================================================*
    Transform a 3D vector
    inXYZ and outXYZ may be the same object
 *======================================================================*/
    void Transform
    (
        CSFloat64 inX,              // [in] initial X position
        CSFloat64 inY,              // [in] initial Y position
        CSFloat64 inZ,              // [in] initial Z position
        CSFloat64& outX,            // [out] transformed X position
        CSFloat64& outY,            // [out] transformed Y position
        CSFloat64& outZ             // [out] transformed Z position
    );

private:

    CSFloat64   m_transform[4][4];

};

#endif


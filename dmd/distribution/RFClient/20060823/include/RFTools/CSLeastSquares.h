
/*
**   C S L e a s t S q u a r e s . h
*/


/*============================================================================*
 |                                                                            |
 |  Copyright (C) 2006, Credence Systems Corporation                          |
 |  7899 Lexington, Suite 104                                                 |
 |  Colorado Springs, CO 80920                                                |
 |                                                                            |
 |  All rights reserved. The source code contained in this file is a          |
 |  proprietary trade secret of Credence. No part of this program may be      |
 |  copied, transmitted, or duplicated by any means without prior written     |
 |  approval of Credence.                                                     |
 |                                                                            |
 *============================================================================*/


# ifndef CSLeastSquares_H
# define CSLeastSquares_H


#include "RFToolsLibrary.h" // Place before all other Credence header files!
#include "CSTypes.h"



/*
** The CSLeastSquares class provides functionality to compute a straight-line
** approximation of given X-Y data. The method used is commonly known as the
** Least Squares Straight Line Approximation.
**
** In order to use this class, the user must first create an instance object
** as follows:
**
**    CSLeastSquares myLeastSquares ;
**
** This creates a variable "myLeastSquares" that can be used to compute the
** least squares approximation.
**
** The user must give the "myLeastSquares" variable the X-Y data to
** approximate. This is done with the "SetSampleData" function call. For
** example:
**
**    float xData[ 5 ] ;
**    xData[ 0 ] = -1.0f ;
**    xData[ 1 ] =  0.0f ;
**    xData[ 2 ] =  5.0f ;
**    xData[ 3 ] =  6.0f ;
**    xData[ 4 ] = 10.0f ;
**
**    float yData[ 5 ] ;
**    yData[ 0 ] =  10.0f ;
**    yData[ 1 ] =   9.0f ;
**    yData[ 2 ] =   0.0f ;
**    yData[ 3 ] =  -1.0f ;
**    yData[ 4 ] = -15.0f ;
**
**    myLeastSquares.SetSampleData( xData, yData, 5 ) ;
**
** This creates two different arrays of floats. Both arrays have five elements.
** These two arrays hold the x and y coordinates of the data to be
** approximated. These two arrays are passed into the "SetSampleData" function
** along with the number 5 which indicates the sizes of the two arrays.
**
** Now, the user can request the slope and y-intercept of the line that
** approximates the data passed in. This is done with the "GetSlope" (or
** "GetM") function call and the "GetYIntercept" (or "GetB") function call:
**
**    float slope      = myLeastSquares.GetSlope( ) ;
**    float yIntercept = myLeastSquares.GetYIntercept( ) ;
*/

class RFTOOLS_LINKSPEC CSLeastSquares
{

//   C o n s t r u c t o r s

public:

    /*
    ** Constructor. The constructor takes no parameters.
    */

    CSLeastSquares( ) ;



//   D e s t r u c t o r

public:

    /*
    ** Destructor. This is automatically called whenever a "CSLeastSquares"
    ** object is deleted.
    */

    ~CSLeastSquares( ) ;



//   P u b l i c   F u n c t i o n s

public:

    /*
    ** This function returns the y-intercept of the approximation line. The
    ** y-intercept is often called "b". It is the "b" of "y = mx + b". This
    ** function is identical to "GetYIntercept". They both return the same
    ** value.
    **
    ** Note this function must be called AFTER calling "SetSampleData". As soon
    ** as the "SetSampleData" function has been called, the y-intercept ("b")
    ** is available.
    */

    CSFloat32 GetB( ) ;



    /*
    ** This function returns the slope of the approximation line. The slope is
    ** often called "m". It is the "m" of "y = mx + b". This function is
    ** identical to "GetSlope". They both return the same value.
    **
    ** Note this function must be called AFTER calling "SetSampleData". As soon
    ** as the "SetSampleData" function has been called, the slope ("m") is
    ** available.
    */

    CSFloat32 GetM( ) ;



    /*
    ** This function returns the slope of the approximation line. The slope is
    ** often called "m". It is the "m" of "y = mx + b". This function is
    ** identical to "GetM". They both return the same value.
    **
    ** Note this function must be called AFTER calling "SetSampleData". As soon
    ** as the "SetSampleData" function has been called, the slope ("m") is
    ** available.
    */

    CSFloat32 GetSlope( ) ;



    /*
    ** This function returns the y-intercept of the approximation line. The
    ** y-intercept is often called "b". It is the "b" of "y = mx + b". This
    ** function is identical to "GetB". They both return the same value.
    **
    ** Note this function must be called AFTER calling "SetSampleData". As soon
    ** as the "SetSampleData" function has been called, the y-intercept ("b")
    ** is available.
    */

    CSFloat32 GetYIntercept( ) ;



    /*
    ** This function allows the user to specify the x and y data to
    ** approximate. This function takes three parameters: an array of "x" data,
    ** an array of "y" data (must be the same length as "x" array), and an
    ** integer that specifies how long the "x" and "y" arrays are.
    **
    ** The first element of the "x" array is paired with the first element of
    ** the "y" array to form the first x-y coordinate. Likewise the second
    ** elements are paired to form the second x-y coordinate. And so on.
    */

    void SetSampleData
    (
        const CSFloat32* xData,
        const CSFloat32* yData,
              CSUInt32   xyLength
    ) ;



    /*
    ** This function allows the user to specify the x and y data to
    ** approximate. This function takes three parameters: an array of "x" data,
    ** an array of "y" data (must be the same length as "x" array), and an
    ** integer that specifies how long the "x" and "y" arrays are.
    **
    ** The first element of the "x" array is paired with the first element of
    ** the "y" array to form the first x-y coordinate. Likewise the second
    ** elements are paired to form the second x-y coordinate. And so on.
    */

    void SetSampleData
    (
        const CSFloat64* xData,
        const CSFloat64* yData,
              CSUInt32   xyLength
    ) ;



    //   I n s t a n c e   V a r i a b l e s

private:

    CSFloat32 m_slope      ;
    CSFloat32 m_yIntercept ;

} ; // end CSLeastSquares


# endif // CSLeastSquares_H


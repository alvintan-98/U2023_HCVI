
#ifndef CSWindow_H
#define CSWindow_H

/*=======================================================*
 |                                                       |
 |  Copyright (C) 2001, Credence Systems Corp.           |
 |  Modulation Instruments Division                      |
 |  7606 N Union Blvd                                    |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments.  |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments.    |
 |                                                       |
 *=======================================================*/

#include "RFToolsLibrary.h"     // Place before all other Credence header files!

#include "CSTypes.h"
#include "CSFrequency.h"
#include "CSStatus.h"

// valid window shapes

typedef CSUInt32 WindowShape;
static const WindowShape WINDOW_SHAPE_RECT      = 0;
static const WindowShape WINDOW_SHAPE_HAMMING   = 1;
static const WindowShape WINDOW_SHAPE_BH3       = 2;
static const WindowShape WINDOW_SHAPE_BH4       = 3;
static const WindowShape WINDOW_SHAPE_MAX       = 4;

INTERNAL_USE_FILE

class CSComplex32;

/*============================================================*
    Get the string for the specified shape
 *============================================================*/
RFTOOLS_LINKSPEC extern const char* GetWindowShapeString
(
    WindowShape shape
);

/*============================================================*
    Get the string for the specified shape
 *============================================================*/
RFTOOLS_LINKSPEC extern const char* GetWindowShapeDEFINEString
(
    WindowShape shape
);

/*============================================================*
    Get the shape which the string represents
 *============================================================*/
RFTOOLS_LINKSPEC extern WindowShape GetWindowShape
(
    const CSChar* shapeString
);

typedef enum 
{
    WINDOW_INVALID_SETUP = 1
} CSWindowErrorCode;



class RFTOOLS_LINKSPEC CSWindow
{

public:

/*============================================================*
    Constructor
 *============================================================*/
    CSWindow
    (
        WindowShape windowType, // [in] window type
        CSInt32 numPoints,      // [in] number of points in window
        CSStatus& status,       // (Status)
        CSFloat32 gaussBW = 0.7f
    );
    
/*============================================================*
    Destructor
 *============================================================*/
	~CSWindow();

/*============================================================*
    GetWindowArray() - Get pointer to window values array
 *============================================================*/
    CSFloat32* GetWindowArray() const {return m_pWindowValues;}

/*============================================================*
    GetNumPoints() - Get number of point in window values array
 *============================================================*/
    CSUInt32 GetNumPoints() const {return m_numPoints;}

/*============================================================*
    GetGaussianBW() - Get gaussian bandwidth
 *============================================================*/
    CSFloat32 GetGaussBW() const {return m_gaussBW;}

/*============================================================*
    SetGaussianBW() - Set gaussian bandwidth
 *============================================================*/
	void SetGaussianBW
    (
        CSFloat32 gaussBW,
        CSStatus& status
    );

/*============================================================*
    More window functions
 *============================================================*/

/*============================================================*
    compute a rectangular window
 *============================================================*/
    static void MakeRectangular
    (
        CSUInt32 nPoints,           // [in]  number of points in the data
        CSFloat32* pWindow          // [out] pointer to window data
    );

/*============================================================*
    compute a Hamming window
 *============================================================*/
    static void MakeHamming
    (
        CSUInt32 nPoints,           // [in]  number of points in the data
        CSFloat32* pWindow          // [out] pointer to window data
    );

/*============================================================*
    compute a BH3 window
 *============================================================*/
    static void MakeBH3
    (
        CSUInt32 nPoints,           // [in]  number of points in the data
        CSFloat32* pWindow          // [out] pointer to window data
    );

/*============================================================*
    compute a BH4 window
 *============================================================*/
    static void MakeBH4
    (
        CSUInt32 nPoints,           // [in]  number of points in the data
        CSFloat32* pWindow          // [out] pointer to window data
    );

/*============================================================*
    compute a Gaussian window
 *============================================================*/
    static void MakeGaussian
    (
        CSFloat32 gaussBW,          // [in]  Gaussian bandwidth
        CSUInt32 nPoints,           // [in]  number of points in the data
        CSFloat32* pWindow          // [out] pointer to window data
    );

/*============================================================*
    Get power adjustment
 *============================================================*/
    static CSFloat32 GetPowerAdjustment
    (
        CSUInt32 nPoints,           // [in]  number of points in the data
        const CSFloat32* pWindow    // [in] pointer to window data
    );

/*============================================================*
    compute the ResBW given the specified parameters
 *============================================================*/
    static CSFrequency ComputeResBW
    (
        CSInt32 sampleRate,         // [in] sample rate (samples/sec)
        CSInt32 numSamples,         // [in] number of samples
        WindowShape shape           // [in] window shape
    );

/*============================================================*
    compute the Number of samples needed to acquire
    given the specified parameters
 *============================================================*/
    static CSUInt32 ComputeNumSamples
    (
        CSFloat64 sampleRate,       // [in] sampleRate
        CSFrequency resBW,          // [in] res BW (Hz)
        WindowShape shape           //  [in] window shape
    );

/*============================================================*
    Apply the BH4 window to the specified buffer
 *============================================================*/
    static void ApplyBH4
    (
        CSFloat32* pBuffer,         // [in,out] pointer to the buffer to window
        CSUInt32 nElements          // [in] length of the buffer
    );

/*============================================================*
    Apply the BH4 window to the specified buffer
 *============================================================*/
    static void ApplyBH4
    (
        CSComplex32* pBuffer,       // [in,out] pointer to the buffer to window
        CSUInt32 nElements          // [in] length of the buffer
    );

/*============================================================*
    Protected data members
 *============================================================*/
protected:
    
    CSFloat32   m_gaussBW;

/*============================================================*
    Private data members
 *============================================================*/
private:
    
    WindowShape m_windowType;
	CSInt32     m_numPoints;
    CSFloat32*  m_pWindowValues; // pointer to array of window values

};

#endif   // ifndef CSWindow_H


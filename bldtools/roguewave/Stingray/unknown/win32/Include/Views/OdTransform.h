/////////////////////////////////////////////////////////////////////////////
//@doc CODTransform
//@module OdTransform.h | Interface of the <c CODTransform> class.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: William Loeb
// <nl>Created: 11/97
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODTRANSFORM_H__
#define __ODTRANSFORM_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////

//@type ODVector2 | A two-element array of floats which represents a
// vector (an x-y pair)
//@xref <t ODMatrix3x2>
typedef float ODVector2[2];

//@type ODMatrix3x2 | A 3 by 2 array of floats used which represents a
// transformation matrix. The CODTransform class is based around this type.
//@xref <t ODVector2>
typedef float ODMatrix3x2[3][2];

/////////////////////////////////////////////////////////////////////////////
// CODTransform
//
//@class Two dimensional transformaion matrix. This is used to transform
// the vertices of components when moved, rotated or scaled.
//@base public | CObject
// 
//@normal
// Coordinates (x,y) can be transformed using this matrix formula:
//
//@iex
// | x'| = | a b | * | x | + | c |
// | y'|   | d e |   | y |   | f |
//
//@normal
// Or, by forming one transformation matrix:
//
//@iex
// | x'|   | a b c |   | x |
// | y'| = | d e f | * | y |
// | 1 |   | 0 0 1 |   | 1 | <- we don't have a third dimension!
//
//@normal
// The middle matrix is what a CODTransform represents. Points in space are 
// transformed by multiplying the matrix by the vector [point.x, point.y, 1]
//
//@xref <t ODMatrix3x2>
class CODTransform : public CObject
{
	DECLARE_SERIAL(CODTransform)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODTransform();
	//@cmember
	/* Copy constructor. */
	CODTransform(const CODTransform& xform);

// Attributes
protected:
	//@cmember
	/* The float array that contains the matrix data. */
	ODMatrix3x2 m_matrix;

public:
	//@cmember
	/* Sets this matrix to the identity matrix. */
	void Identity();
	//@cmember
	/* Returns TRUE if this is an identity matirx. */
	BOOL IsIdentity();
	//@cmember
	/* Constant method to retrieve a single element of the martix. */
	float GetElement(const int x, const int y) const;
	//@cmember
	/* Method to retrieve a reference to an element of the martix. */
	float& GetElementRef(const int x, const int y);

	//@cmember
	/* Translates the matrix by horizontal and vertical offsets. */
	void Translate(int nOffsetX, int nOffsetY);
	//@cmember
	/* Translates the matrix by horizontal and vertical offsets. */
	void Translate(float fOffsetX, float fOffsetY);
	//@cmember
	/* Sets the current translation from the origin. */
	void SetTranslation(const int nDistX, const int nDistY);
	//@cmember
	/* Gets the current translation from the origin. */
	void GetTranslation(int& nDistX, int& nDistY);
	//@cmember
	/* Returns TRUE if the matrix has been translated from the origin. */
	BOOL IsTranslated();

	//@cmember
	/* Rotates the transform. */
	void Rotate(int nAngle);
	//@cmember
	/* Rotates the transform, using the coordinates passed in as the origin. */
	void Rotate(int nAngle, float fOriginX, float fOriginY, CSize sizeAspectRatio = odg_sizeDefaultAspectRatio);
	//@cmember
	/* Gets the current rotation of the transform. */
	int GetRotation();
	//@cmember
	/* Returns TRUE if the transform rotated.  */
	BOOL IsRotated();

	//@cmember
	/* Scales the transform. */
	void Scale(float fScaleX, float fScaleY);
	//@cmember
	/* Scales the transform, using the coordinates passed in as the origin. */
	void Scale(float fScaleX, float fScaleY, float fOriginX, float fOriginY);
	//@cmember
	/* Gets the current scaling factors of the transform. */
	void GetScaling(float& fScaleX, float& fScaleY);
	//@cmember
	/* Returns TRUE if the transform has been scaled. */
	BOOL IsScaled();
	//@cmember
	/* Returns TRUE if the transform has been stretched out of proportion. */
	BOOL IsStretched();

// Operations
public:
	//@cmember
	/* Cast to an XFORM structure. */
	operator XFORM();

	//@cmember
	/* Returns the vector at the supplied x position. */
	ODVector2& operator[](const int x);

	//@cmember
	/* Sets this transform equal to another transform. */
	CODTransform& operator=(const CODTransform& xform);

	//@cmember
	/* Tests for equality against another transform. */
	BOOL operator==(const CODTransform& xform) const;
	//@cmember
	/* Tests for inequality against another transform. */
	BOOL operator!=(const CODTransform& xform) const;

	//@cmember
	/* Calculates the addition of another transform to this one. */
	CODTransform operator+(const CODTransform& xform) const;
	//@cmember
	/* Calculates the subtraction of another transform from this one.  */
	CODTransform operator-(const CODTransform& xform) const;
	//@cmember
	/* Calculates the multiplication of another transform with this one.  */
	CODTransform operator*(const CODTransform& xform) const;

	//@cmember
	/* Adds the values of another transform to this one. */
	CODTransform& operator+=(const CODTransform& xform);
	//@cmember
	/* Subtracts the values of another transform from this one. */
	CODTransform& operator-=(const CODTransform& xform);
	//@cmember
	/* Multiplies another transformation matrix with this one. */
	CODTransform& operator*=(const CODTransform& xform);

	//@cmember
	/* Calculates the determinant of the transformation matrix. */
	float Det();

	//@cmember
	/* Transforms a CPoint. */
	CPoint TransformPoint(CPoint point);
	//@cmember
	/* Transforms floating point X and Y values. */
	void TransformPoint(float& x, float& y);
	//@cmember
	/* Transforms an array of points. */
	void TransformPoints(LPPOINT lpPoints, int nCount); 
	//@cmember
	/* Transforms an array of points, placing the result in another array. */
	void TransformPoints(LPPOINT lpBefore, LPPOINT lpAfter, int nCount); 

	//@cmember
	/* Performs an inverse transform on a CODPoint. */
	CPoint InvTransformPoint(CPoint point);
	//@cmember
	/* Performs an inverse transform on an array of points. */
	void InvTransformPoints(LPPOINT lpPoints, int nCount); 
	//@cmember
	/* Performs an inverse transform on an array of points, 
	   placing the result in another array.  */
	void InvTransformPoints(LPPOINT lpBefore, LPPOINT lpAfter, int nCount); 

// Implementation
public:
	//@cmember
	/* Serializes the line properties. */
	virtual void Serialize(CArchive& ar);

#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

/////////////////////////////////////////////////////////////////////////////
// CODTransform inline methods

//@mfunc Constant method to retrieve a single element of the martix.
//@rdesc The matrix element at [x][y]
//@parm The x value for the array.
//@parm The y value for the array.
inline float CODTransform::GetElement(const int x, const int y) const
{ 
	return m_matrix[x][y]; 
}

//@mfunc Method to retrieve a reference to an element of the martix.
//@rdesc Reference to the matrix element at [x][y]
//@parm The x value for the array.
//@parm The y value for the array.
inline float& CODTransform::GetElementRef(const int x, const int y)
{ 
	return m_matrix[x][y]; 
}

//@mfunc Calculates the determinant of the transformation matrix.
//@rdesc The determinant calculated from the first two columns of the matrix.
inline float CODTransform::Det()
{ 
	return m_matrix[0][0]*m_matrix[1][1] - m_matrix[0][1]*m_matrix[1][0]; 
}

/////////////////////////////////////////////////////////////////////////////
// CODTransform member variable descriptions
//
//@mdata ODMatrix3x2 | CODTransform | m_matrix | The array of floating  
// point numbers that contains the matrix data.

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODTRANSFORM_H__

/////////////////////////////////////////////////////////////////////////////

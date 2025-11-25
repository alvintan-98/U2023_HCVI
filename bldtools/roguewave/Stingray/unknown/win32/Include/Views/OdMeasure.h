/////////////////////////////////////////////////////////////////////////////
//@doc CODMeasure
//@module OdMeasure.h | Interface of the <c CODMeasure> class.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: Jeff Boenig
// <nl>Created: 5/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODMEASURE_H__
#define __ODMEASURE_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

//@type OD_UNIT_OF_MEASURE | Unit of measurement.
typedef unsigned short OD_UNIT_OF_MEASURE;
//@flag OD_INCHES | Specifies inches as unit of measurement.
#define OD_INCHES         0
//@flag OD_FEET | Specifies feet as unit of measurement.
#define OD_FEET           1
//@flag OD_YARDS | Specifies yards as unit of measurement.
#define OD_YARDS          2
//@flag OD_MILES | Specifies miles as unit of measurement.
#define OD_MILES          3
//@flag OD_MILLIMETERS | Specifies millimeters as unit of measurement.
#define OD_MILLIMETERS    4
//@flag OD_CENTIMETERS | Specifies centimeters as unit of measurement.
#define OD_CENTIMETERS    5
//@flag OD_METERS | Specifies meters as unit of measurement.
#define OD_METERS         6
//@flag OD_KILOMETERS | Specifies kilometers as unit of measurement.
#define OD_KILOMETERS     7
//@flag OD_POINTS | Specifies points as unit of measurement.
#define OD_POINTS         8

/////////////////////////////////////////////////////////////////////////////
// CODMeasure
//
//@class Encapsulates a real number and a unit of measure. Objects of this
// type are aware of their unit of measurement and can easily be converted
// from one unit of measurement to another. A conversion matrix is used to
// store conversion ratios between all units of measure, so conversions
// consist of one access to an NxN array and one floating point multiply.
//
// Conversions can be performed by calling the <mf CODMeasure::Convert> method.
// A float cast operator is provided so that the value of the measurement
// can be substituted in places where a float is expected.
//
// The comparison operators perform automatic conversion on one of the
// arguments to ensure that comparisons are performed on values that are in
// a common unit of measure. For example, if you compare a CODMeasure that
// contains yards to one that contains millimeters, the CODMeasure object
// is smart enough to convert yards to millimeters so that the result of
// the comparison is valid.
//
class CODMeasure
{
public:
	//@cmember
	/* Constructor. */
	CODMeasure(const OD_UNIT_OF_MEASURE units = OD_INCHES, const float fValue = 0.0f);
	//@cmember
	/* Constructor. */
	CODMeasure(const OD_UNIT_OF_MEASURE units, const CODMeasure& src);
	//@cmember
	/* Copy constructor. */
	CODMeasure(const CODMeasure& src);

	//@cmember
	/* Return measurement as a float. */
	operator float() const;
	//@cmember
	/* Perform assignment of a CODMeasure object. */
	CODMeasure& operator=(const CODMeasure& src);
	//@cmember
	/* Perform assignment of a float value. */
	CODMeasure& operator=(const float fValue);

	//@cmember
	/* Compare two measurements for equality. */
	BOOL operator==(const CODMeasure& m) const;
	//@cmember
	/* Compare two measurements for inequality. */
	BOOL operator!=(const CODMeasure& m) const;
	//@cmember
	/* Is this measurement less than. */
	BOOL operator<(const CODMeasure& m) const;
	//@cmember
	/* Is this measurement greater than. */
	BOOL operator>(const CODMeasure& m) const;
	//@cmember
	/* Is this measurement less than or equal. */
	BOOL operator<=(const CODMeasure& m) const;
	//@cmember
	/* Is this measurement greater than or equal. */
	BOOL operator>=(const CODMeasure& m) const;

	//@cmember
	/* Convert the given value into units supported by this object. */
	virtual CODMeasure& Convert(const CODMeasure& src);
	//@cmember
	/* Convert the given value into units supported by this object. */
	virtual CODMeasure& Convert(const OD_UNIT_OF_MEASURE units, const float fValue);

	//@cmember
	/* Set the unit of measure. */
	void SetUnits(const OD_UNIT_OF_MEASURE units);
	//@cmember
	/* Get the unit of measure. */
	OD_UNIT_OF_MEASURE GetUnits() const;

	//@cmember
	/* Get resource ID for a given unit of measure. */
	static UINT GetResId(const OD_UNIT_OF_MEASURE units);

	//@cmember
	/* Measures the size of one logical unit on the screen. */
	static void MeasureLogicalUnit(const int nMapMode,
	                               const CSize& szWndExt,
	                               const CSize& szVpExt,
	                               CODMeasure& logXUnit,
	                               CODMeasure& logYUnit);

	//@cmember
	/* Determines if the given unit of measure is metric or not */
	static BOOL IsMetric(const OD_UNIT_OF_MEASURE units);

protected:
	//@cmember
	/* Value of measurement */
	float m_fValue;
	//@cmember
	/* Unit of measurement */
	OD_UNIT_OF_MEASURE m_units;
};

///////////////////////////////////////////////////////////////////////////
// CODMeasure inline methods

//@mfunc Return measurement as a float.
//@rdesc Measurement as a floating point value.
inline CODMeasure::operator float() const
{
	return m_fValue;
}

//@mfunc Set the unit of measure.
//@rdesc void
//@parm Unit of measure.
inline void CODMeasure::SetUnits(const OD_UNIT_OF_MEASURE units)
{
	m_units = units;
}

//@mfunc Set the unit of measure.
//@rdesc Unit of measure.
inline OD_UNIT_OF_MEASURE CODMeasure::GetUnits() const
{
	return m_units;
}

//@mfunc Perform assignment of a CODMeasure object.
//@rdesc Reference to the object that receives the value.
//@parm Measurement value to assign to the object.
inline CODMeasure& CODMeasure::operator=(const float fValue)
{
	m_fValue = fValue;
	return *this;
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODMEASURE_H__

/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
//@doc CODRuler
//@module OdRuler.h | Interface of the <c CODRuler> class.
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
#pragma once
#ifndef __ODRULER_H__
#define __ODRULER_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

#include <foundation\Mvc\MFC\MvcLogicalPart.h>

class CODComponent;


/////////////////////////////////////////////////////////////////////////////
// IODRuler
//
//@class Interface for conversion of logical units to and from real-world
// measurements.
//
class IODRuler
{
public:
	//@cmember
	/* Sets the current unit of measure. */
	virtual void SetUnitOfMeasure(const OD_UNIT_OF_MEASURE units) = 0;
	//@cmember
	/* Gets the current unit of measure. */
	virtual OD_UNIT_OF_MEASURE GetUnitOfMeasure() const = 0;

	//@cmember
	/* Sets a scaling factor for measurements. */
	virtual void SetMeasurementScale(const CODMeasure& scaleFrom, const CODMeasure& scaleTo) = 0;
	//@cmember
	/* Returns the ratio used to scale measurements. */
	virtual float GetScaleRatio() const = 0;

	//@cmember
	/* Converts from real measurement to logical units. */
	virtual void MeasureToLog(const CODMeasure& measure, float& fLog, const BOOL bVertical = TRUE) = 0;
	//@cmember
	/* Converts from logical units to real measurement. */
	virtual void LogToMeasure(const float& fLog, CODMeasure& measure, const BOOL bVertical = TRUE) = 0;

	//@cmember
	/* Measure the width and height of a component. */
	virtual void MeasureSize(CODComponent* pComp, CODMeasure& width, CODMeasure& height) = 0;
	//@cmember
	/* Measure the position of a component. */
	virtual void MeasurePosition(CODComponent* pComp, CODMeasure& x, CODMeasure& y,
	                             const OD_CONTROL_POINT nControlPoint = OD_TOP_LEFT) = 0;
};

/////////////////////////////////////////////////////////////////////////////
// CODRuler
//
//@class A ruler object measures logical units in an MvcLogicalPart.
//
//@base public | IODRuler
//
class CODRuler : public IODRuler
{
public:
	//@cmember
	/* Constructor. */
	CODRuler(sfl::MvcLogicalPart* pLogPart);
	//@cmember
	/* Destructor. */
	virtual ~CODRuler();

	//@cmember
	/* Gets the current unit of measure. */
	virtual OD_UNIT_OF_MEASURE GetUnitOfMeasure() const;
	//@cmember
	/* Sets the current unit of measure. */
	virtual void SetUnitOfMeasure(const OD_UNIT_OF_MEASURE units);

	//@cmember
	/* Gets the size of one logical unit on the output device. */
	virtual void GetLogicalUnitMeasure(CODMeasure& logXUnit, CODMeasure& logYUnit);
	//@cmember
	/* Sets the size of one logical unit on the output device. */
	virtual void SetLogicalUnitMeasure(const CODMeasure& logXUnit, const CODMeasure& logYUnit);

	//@cmember
	/* Gets scaling factor for measurements. */
	virtual void GetMeasurementScale(CODMeasure& scaleFrom, CODMeasure& scaleTo);
	//@cmember
	/* Sets a scaling factor for measurements. */
	virtual void SetMeasurementScale(const CODMeasure& scaleFrom, const CODMeasure& scaleTo);
	//@cmember
	/* Returns the ratio used to scale measurements. */
	virtual float GetScaleRatio() const;

	//@cmember
	/* Converts from real measurement to logical units. */
	virtual void MeasureToLog(const CODMeasure& measure, float& fLog, const BOOL bVertical = TRUE);
	//@cmember
	/* Converts from logical units to real measurement. */
	virtual void LogToMeasure(const float& fLog, CODMeasure& measure, const BOOL bVertical = TRUE);

	//@cmember
	/* Measure the width and height of a component. */
	virtual void MeasureSize(CODComponent* pComp, CODMeasure& width, CODMeasure& height);
	//@cmember
	/* Measure the position of a component. */
	virtual void MeasurePosition(CODComponent* pComp, CODMeasure& x, CODMeasure& y,
	                             const OD_CONTROL_POINT nControlPoint = OD_TOP_LEFT);

protected:
	//@cmember
	/* Pointer to logical part measured by this ruler. */
	sfl::MvcLogicalPart* m_pLogPart;
	//@cmember
	/* Unit of measurement for the ruler. */
	OD_UNIT_OF_MEASURE m_units;
	//@cmember
	/* Denominator in measurement scaling ratio. */
	CODMeasure m_measureScaleFrom;
	//@cmember
	/* Numerator in measurement scaling ratio. */
	CODMeasure m_measureScaleTo;
	//@cmember
	/* Ratio used to scale measurements. */
	float m_fMeasureScaleRatio;
};

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODRULER_H__

/////////////////////////////////////////////////////////////////////////////

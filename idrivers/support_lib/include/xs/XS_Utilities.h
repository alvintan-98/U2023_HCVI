#pragma once
//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_Utilities.h
// Created: Dec 20, 2010
// Description: General purpose utilities declaration used by X-Series digital.
//

#ifndef PIN_SUPPORT_H
#include <dev/PinSupport.h>
#endif

#ifndef UTL_WAVEFORM_SUPPORT_H
#endif


#define XS_NUM_DIGITAL_CHANNELS 1024
#include <register_names.h> // for enum reg_names

// ---------------------------------------------------------------------------

// API to ensure PinML/Pgid information is up-to-date in former TPA pgid data-structures.
void XS_VerifyPinGroup (const UTL::PinML &pins);
void XS_VerifyPinGroup (const utl_IPinML &pins);
void XS_VerifyPinGroup (const int &pgid);

// **************************************************************
// Write support for PinML

void evWrite(reg_names reg, const UTL::PinML &pins, const UTL::IntS &val);

void evWrite(reg_names reg, const UTL::PinML &pins, const UTL::IntM &val);
void evWrite(reg_names reg, const UTL::PinML &pins, const UTL::IntS1D &val);

void evWrite(reg_names reg, const UTL::PinML &pins, const UTL::IntM1D &val);

void evWrite(reg_names reg, const UTL::PinML &pins, const UTL::UnsignedS &val);
void evWrite(reg_names reg, const UTL::PinML &pins, const UTL::UnsignedM &val);
void evWrite(reg_names reg, const UTL::PinML &pins, const UTL::UnsignedS1D &val);
void evWrite(reg_names reg, const UTL::PinML &pins, const UTL::UnsignedM1D &val);

void evWrite(reg_names reg, const UTL::PinML &pins, const UTL::FloatS &val);
void evWrite(reg_names reg, const UTL::PinML &pins, const UTL::FloatM &val);
void evWrite(reg_names reg, const UTL::PinML &pins, const UTL::FloatS1D &val);
void evWrite(reg_names reg, const UTL::PinML &pins, const UTL::FloatM1D &val);

// **************************************************************
// Write support for utl_IPinML

void evWrite(reg_names reg, const utl_IPinML &pins, const UTL::IntS &val);

void evWrite(reg_names reg, const utl_IPinML &pins, const UTL::IntM &val);
void evWrite(reg_names reg, const utl_IPinML &pins, const UTL::IntS1D &val);

void evWrite(reg_names reg, const utl_IPinML &pins, const UTL::IntM1D &val);

void evWrite(reg_names reg, const utl_IPinML &pins, const UTL::UnsignedS &val);
void evWrite(reg_names reg, const utl_IPinML &pins, const UTL::UnsignedM &val);
void evWrite(reg_names reg, const utl_IPinML &pins, const UTL::UnsignedS1D &val);
void evWrite(reg_names reg, const utl_IPinML &pins, const UTL::UnsignedM1D &val);

void evWrite(reg_names reg, const utl_IPinML &pins, const UTL::FloatS &val);
void evWrite(reg_names reg, const utl_IPinML &pins, const UTL::FloatM &val);
void evWrite(reg_names reg, const utl_IPinML &pins, const UTL::FloatS1D &val);

void evWrite(reg_names reg, const utl_IPinML &pins, const UTL::FloatM1D &val);

void evWrite(reg_names reg, const utl_PinSRec &rec, int val);

void evWrite(reg_names reg, const utl_PinSRec &rec, unsigned val);

void evWrite(reg_names reg, const utl_PinSRec &rec, double val);

// **************************************************************
// Read support for PinML

void evRead(reg_names reg, const UTL::PinML &pins, UTL::IntS &val);
void evRead(reg_names reg, const UTL::PinML &pins, UTL::IntM &val);
void evRead(reg_names reg, const UTL::PinML &pins, UTL::IntS1D &val);

void evRead(reg_names reg, const UTL::PinML &pins, UTL::IntM1D &val);

void evRead(reg_names reg, const UTL::PinML &pins, UTL::UnsignedS &val);
void evRead(reg_names reg, const UTL::PinML &pins, UTL::UnsignedM &val);
void evRead(reg_names reg, const UTL::PinML &pins, UTL::UnsignedS1D &val);
void evRead(reg_names reg, const UTL::PinML &pins, UTL::UnsignedM1D &val);

void evRead(reg_names reg, const UTL::PinML &pins, UTL::FloatS &val);
void evRead(reg_names reg, const UTL::PinML &pins, UTL::FloatM &val);
void evRead(reg_names reg, const UTL::PinML &pins, UTL::FloatS1D &val);

void evRead(reg_names reg, const UTL::PinML &pins, UTL::FloatM1D &val);

// **************************************************************
// Read support for utl_IPinML

void evRead(reg_names reg, const utl_IPinML &pins, UTL::IntS &val);
void evRead(reg_names reg, const utl_IPinML &pins, UTL::IntM &val);
void evRead(reg_names reg, const utl_IPinML &pins, UTL::IntS1D &val);

void evRead(reg_names reg, const utl_IPinML &pins, UTL::IntM1D &val);

void evRead(reg_names reg, const utl_IPinML &pins, UTL::UnsignedS &val);
void evRead(reg_names reg, const utl_IPinML &pins, UTL::UnsignedM &val);
void evRead(reg_names reg, const utl_IPinML &pins, UTL::UnsignedS1D &val);

void evRead(reg_names reg, const utl_IPinML &pins, UTL::UnsignedM1D &val);


void evRead(reg_names reg, const utl_IPinML &pins, UTL::FloatS &val);
void evRead(reg_names reg, const utl_IPinML &pins, UTL::FloatM &val);
void evRead(reg_names reg, const utl_IPinML &pins, UTL::FloatS1D &val);

void evRead(reg_names reg, const utl_IPinML &pins, UTL::FloatM1D &val);


void evRead(reg_names reg, const utl_PinSRec &rec, int &val);

void evRead(reg_names reg, const utl_PinSRec &rec, unsigned &val);
void evRead(reg_names reg, const utl_PinSRec &rec, double &val);

//****************************************************************
void evWrite(reg_names reg, int val);
void evRead(reg_names reg, int &val);

void evWrite(reg_names reg, double val);
void evRead(reg_names reg, double &val);

//****************************************************************
// Delay

void evDelay(double delay);

namespace XS {
// ---------------------------------------------------------------------------

/* ***************************************************************************** */
/* Support for timing validation */

inline const char *GetPinName (int pgid)
{
     return UTL_GetPinName(pgid);
}

struct PeriodDataHFM {
    double PeriodValue;		/* floating point value */

    void Init ();
};

class TValPeriodHFM {
     public:
	TValPeriodHFM ();
	TValPeriodHFM (const TValPeriodHFM &);
	~TValPeriodHFM ();

	TValPeriodHFM &operator= (const TValPeriodHFM &);
	void Config (int num_periods, int num_markers);
	PeriodDataHFM *GetPeriodHFM (int &num_plts) const;
	PeriodDataHFM *GetPlts (int plts) const;
	int GetNumMarkers () const;
	int GetNumPlts () const;
	boolean ValidPeriodHFM (int plts) const;
	void Print (FILE *fp, int plts) const;
	void clear ();
     private:
	int NumMarkers;
	std::vector<int> PerDataHFM;
};

typedef std::map<int, double> PeriodMap;

// these should be part of the SV API
bool AllSitesSame (const UTL::FloatM &var);
double GetScalarValue (const UTL::FloatM &var);

};		// namespace XS

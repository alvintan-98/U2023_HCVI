#pragma once

#include "GDTEditableControl.h"

namespace GDTEditor
{

class GDTEditableControlPlot : public GDTEditableControl
{
public:
	// Default constructor.
	GDTEditableControlPlot();

	// Copy constructor.
	GDTEditableControlPlot( const GDTEditableControlPlot &a_Obj );

	// Destructor.
	~GDTEditableControlPlot();

	// Assignment operator.
	GDTEditableControlPlot& operator=( const GDTEditableControlPlot &a_Obj );

	// Function to create object which should represent control.
	virtual wxControl* createObject();

	// This name should be drawn on control.
	virtual void setName( const std::string &a_strName );

	// Based on value control should be updated.
	virtual void setSimulateEnumes( const std::string &a_strSimulateEnums );
};

} // namespace GDTEditor

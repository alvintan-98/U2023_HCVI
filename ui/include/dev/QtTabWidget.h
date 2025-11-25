/*************************************************************************\
* (c) Copyright 2014, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/** @file
    @brief Qt Action widget for event recording
    @ingroup GUI */

#include "dev/QtWidget.h"
#include <QtWidgets/QTabWidget>

namespace LTXC { namespace GUI {


/// Qt Action widget for AGUT support
class QtTabWidget: public QtWidget
{
// @cond INTERNAL
	Q_OBJECT;
// @endcond

private slots:

	// Respond to current tab changed signal
	void currentTabChanged(int index);

protected:

	/// Get the native widget:
    QTabWidget* GetNativeWidget()
    {return dynamic_cast<QTabWidget*>(Widget);}

	/// Play an event. 
    /** The event format is the same as in RecordEvent. The recorder will 
    	display an error if EVENT_INVALID is returned.
        This particular method supports only the Dump event. */
    virtual EVENT_STATUS PlayEventInMainLoop (const std::string& event);

	/// Check if an event has occurred. Should be implemented in derived classes.
    /** The event format is the same as in RecordEvent. The recorder will 
    	display an error if EVENT_INVALID is returned. EVENT_MISMATCH indicates
        that the event has not occurred yet. */
    virtual EVENT_STATUS CheckForEventInMainLoop (const std::string& event);

	/// Append the widget status to the dump file. Should be implemented in derived classes.
    /** The indentation allows for a more readable output of the widget hierarchy. 
        Should use the RecordingManager::AppendDump method to write to the file.
        The default implementation calls the Dump method of the child widgets
        if there are any. The indent is in tabs. */
    virtual void DumpInMainLoop (int indent);

public:

	/// Constructor. 
    /** Register the widget with the recorder and its parent (if not NULL). */
    QtTabWidget (QtRecordingManager& recman, 
    			  QTabWidget* widget, QtWidget* parent, 
                  const std::string& name, const std::string& type);
};

}}

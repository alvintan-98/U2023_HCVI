/************************************************************************\
* (c) Copyright 2003 NPTest, Inc., unpublished work.                    *
* This computer program includes Confidential, Proprietary Information  *
* and is a trade secret of NPTest. All use, disclosure, and/or          *
* reproduction is prohibited unless authorized in writing by an officer *
* of NPTest. All Rights Reserved.                                       *
\************************************************************************/

#ifndef __GNUC__
#pragma once
#endif
#ifndef _SAPPHIRE_OVERRIDE_WINDOWS_REPORT_MODE_H_
#define _SAPPHIRE_OVERRIDE_WINDOWS_REPORT_MODE_H_

#ifdef _WINDOWS
#include <crtdbg.h>
#endif


namespace Sapphire
{
	namespace lib
	{
		namespace error
		{
			//! This class overrides the normal Windows error reporting mode.

			class OverrideWindowsReportMode
			{
			public:
				//! Send Windows errors to stderr instead of a dialog box.
				OverrideWindowsReportMode()
				{
#ifdef _WINDOWS
				prev_assert_mode = _CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE);
				_CrtSetReportFile(_CRT_ASSERT, _CRTDBG_FILE_STDERR);
				_CrtSetReportMode(_CRT_ERROR,  _CRTDBG_MODE_FILE);
				_CrtSetReportFile(_CRT_ERROR,  _CRTDBG_FILE_STDERR);
#endif
				}

				//! Restores the original reporting mode.
				~OverrideWindowsReportMode()
				{
#ifdef _WINDOWS
				_CrtSetReportMode(_CRT_ASSERT, prev_assert_mode);
#endif
				}

			private:
				OverrideWindowsReportMode(const OverrideWindowsReportMode &);   ///< Disallowed, not implemented.
				OverrideWindowsReportMode &operator=(const OverrideWindowsReportMode &); ///< Disallowed, not implemented.

				//! Window's ASSERT message destination, restored on exit.

				int prev_assert_mode;
			};
		}
	}
}

#endif // _SAPPHIRE_OVERRIDE_WINDOWS_REPORT_MODE_H_



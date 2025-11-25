#pragma once

#include "UTL_OA_Shmoo.h"
#include <vector>

/// Shmoo algorithm manager singleton (invisible to the user):
class ShmooFormatterManager
{
public:
	/// Obtain a formatter by name:
	static UTL::ShmooFormatter* GetFormatter (std::string const & name);

	/// Obtain all formatters:
	static const std::vector<UTL::ShmooFormatter*>& GetFormatters ();

	/// These methods are called by the ShmooFormatter base class directly.
	/// The concept calls for these to be API in this header file,
	/// but it is unlikely anything else needs to call these.

	/// Register a formatter.
	static void AddFormatter (UTL::ShmooFormatter* formatter);

	/// Unregister a formatter:
	static void RemoveFormatter (UTL::ShmooFormatter* formatter);
};
#pragma once

#include "UTL_OA_Shmoo.h"
#include <vector>

/// Shmoo algorithm manager singleton (invisible to the user):
class ShmooAlgorithmManager
{
public:
	/// Obtain an algorithm by name:
	static UTL::ShmooAlgorithm* GetAlgorithm (std::string const & name);

	/// Obtain all algorithms:
	static const std::vector<UTL::ShmooAlgorithm*>& GetAlgorithms ();

	/// These methods are called by the ShmooAlgorithm base class directly.
	/// The concept calls for these to be public API in this header file,
	/// but it is unlikely anything else needs to call these.

	/// Register an algorithm.
	static void AddAlgorithm (UTL::ShmooAlgorithm* algorithm);

	/// Unregister an algorithm:
	static void RemoveAlgorithm (UTL::ShmooAlgorithm* algorithm);
};

// built-in algorithm names
class ShmooAlgorithmName
{
public:
        static const char *Scan;         // SCAN
        static const char *Binary;       // BINARY_SEARCH
        static const char *Linear;       // LINEAR_SEARCH
        static const char *BinLin;       // BINLIN_SEARCH
        static const char *LinLin;       // LINLIN_SEARCH
        static const char *SerialBinary; // SERIAL_BINARY_SEARCH
        static const char *SerialLinear; // SERIAL_LINEAR_SEARCH
        static const char *SerialBinLin; // SERIAL_BINLIN_SEARCH
        static const char *SerialLinLin; // SERIAL_LINLIN_SEARCH
};

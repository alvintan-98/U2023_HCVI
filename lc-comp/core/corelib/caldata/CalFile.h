/*************************************************************************\    
* (c) Copyright 2009-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 * Provides the CalFile::Container for the CalData facility.
 *
*/
/*
Acknowledgments: BAFritzsche: Initial creation 2009.
*/

#pragma once

#include "CalData.h"
#include <string>

namespace LTXC
{
	namespace Core { // We are in the Core component.

		class CalFile : public CalData::Container {
			const std::string _fileName;

		protected:
			virtual ~CalFile();	// Only deletable by baseclass destroy method.

		public:
			CalFile(const std::string&);

			std::string getName() const;
			std::string getFileName() const { return _fileName; }

			// User takes ownership and needs to
			//  close & delete objects when complete.
			Cosmos::XmlParser::InFile *openInFile();

			std::ostream *openOutFile();

		private: // Disallow copies of any kind.
			CalFile(const CalFile&);
			CalFile &operator=(const CalFile&);
		};
	}
}


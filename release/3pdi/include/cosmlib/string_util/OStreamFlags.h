/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once


/*
Acknowledgments: Copied from XTOS system SW.
*/

#include <ostream>

namespace LTXC
{
	namespace Cosmos {

		class OStreamFlags {
		public:
			// Insertion operator.
			static std::ostream &html(std::ostream &os);

			// Insertion operator.
			static std::ostream  &xml(std::ostream &os);

			// Insertion operator.
			static std::ostream &text(std::ostream &os);

			// Stream test operator.
			static bool isHtml(std::ostream &os);

			// Stream test operator.
			static bool  isXml(std::ostream &os);

		private: // Disallow construction of any type.
			OStreamFlags();
			~OStreamFlags();
			OStreamFlags(const OStreamFlags&);
			OStreamFlags &operator=(const OStreamFlags&);
		};
	}
}


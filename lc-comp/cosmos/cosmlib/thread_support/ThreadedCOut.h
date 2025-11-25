/*************************************************************************\
* (c) Copyright 2013-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/*! @file
 * This file provides access to a thread-buffered std::ostream object
 *  to use in place of std::cout.  
 *
 * @class LTXC::Cosmos::ThreadedCOut
 *
 * This is thread-buffered std::ostream object so use in place of std::cout.
 *  This object buffers data in the context of the executing thread and outputs 
 *  to the std::cout on flush() commands, which is implied with std::endl events.
 *  NOTE: embedded "\n" will not trigger a flush event, allowing multi-line outputs 
 *        where needed, matching the default cout output flush handling.
 * 
 *  The interface is to be used inplace of the std::cout interface.
 *
 *  The default std::cout is thread-safe but only guarantee's thread seperation 
 *  on a << usage basis, resulting in inter-mixed thread output streams.
 *  This object provides the system threading environment with a clean 
 *  cout-output which is not garbled across threads.
 *
 * @par
 * <B>Example usage:</B>
 * @verbatim
 *   LTXC::Cosmos::ThreadedCOut::get()<< "my output info"<<std::endl;
 * @endverbatim
 *
 * <B>Example usage:</B>
 * @verbatim
 *   std::ostream &ostr(LTXC::Cosmos::ThreadedCOut::get());
 *   ostr<< "my output info A"<<std::endl;
 *    ...
 *   ostr<< "my output info B"<<std::endl;
 * @endverbatim
 *
 */

#include <ostream>

namespace LTXC
{
	namespace Cosmos
	{
		class ThreadedCOut {
		public:

			static std::ostream &get(); // Get reference to the thread buffered ostream object.

		private: // Static content only.  Disallow all types of object creation.
			ThreadedCOut();
			ThreadedCOut(const ThreadedCOut&);
			ThreadedCOut &operator=(const ThreadedCOut&);
		};
	}
}

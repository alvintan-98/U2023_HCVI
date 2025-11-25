/*************************************************************************\
* (c) Copyright 2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once



namespace LTXC
{
	namespace Cosmos
	{
		/// Calculates the best execution style.
		/** This class will measure multiple execution periods (the time
		    between calling the start() and the stop() methods), record the
        	execution time for both parallel and serial executions, and then
		    decide which style is the quickest.
		    Autotuning can be disabled by setting the LTXC_FORCE_AUTOTUNE
		    environment variable to either PARALLEL or SERIAL (case
		    insensitive). */

		class AutoTune
		{
		public:
			AutoTune();
			AutoTune(bool measure);

			bool isMeasuring() {return measure;}
			bool isParallel()  {return parallel;}

			void start() {if (measure) startTimer();}
			void stop()  {if (measure) stopTimer();}

		private:
			void startTimer();
			void stopTimer();

			bool measure;
			bool parallel;
			int count;
			double sumOfDuration[2];
			double sumOfSquaredDuration[2];
			unsigned long long startTime;
		};
	}
}


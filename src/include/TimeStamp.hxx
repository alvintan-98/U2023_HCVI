#ifndef TIMESTAMP_HXX
#define TIMESTAMP_HXX
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: TimeStamp.hxx - A class to help with performance analysis

	Created: Don Organ  July 29, 1992

 ***************************************************************************/

#include <sys/time.h>
#include <sys/resource.h>
#include <tr_typedefs.h>
#include <stdio.h>



class ev_TimeStamp
{
	public:
		ev_TimeStamp(const char*subroutine_name, const char*file, int line_no);
		~ev_TimeStamp();

			void	Submit(const char* descript, const char*file, int line_no, boolean do_strobe=FALSE);
		static	void	Initialize();
	private:
		const	char*	file_name;
		const	char*	description;
			int	line;
			int	indent;
			double	system_time;
			double	interval_time;

		static	int	nest_level;
		static	ev_TimeStamp *table;
		static	int	table_index;
		static	int	master_index;
		static	rusage	rusage_struct;





		ev_TimeStamp();		/* For array initialization only */
		ev_TimeStamp(ev_TimeStamp&);	/* Not available */
		ev_TimeStamp& operator=(ev_TimeStamp&);	/* Not available */

};	/* class ev_TimeStamp */

#if TIMESTAMP_ANALYSIS || TIMESTAMP_RANDOM
#define TIMESTAMP_INIT			ev_TimeStamp::Initialize()
#define TIMESTAMP_SUMMARY		ev_TimeStamp::GenerateReport()
#else
#define TIMESTAMP_INIT
#define TIMESTAMP_SUMMARY
#endif

#ifdef TIMESTAMP_ANALYSIS
#define TIMESTAMP_SECTION(description)	ev_TimeStamp TimeStamp((description),__FILE__,__LINE__)
#define TIMESTAMP(description)		TimeStamp.Submit((description),__FILE__,__LINE__)
#define TIMESTAMP_STROBE(description)	TimeStamp.Submit((description),__FILE__,__LINE__,TRUE)
#define TIMESTAMP_MASTER(description)	TimeStamp.MasterSubmit((description),__FILE__,__LINE__)
#else
#define TIMESTAMP_SECTION(description)
#define TIMESTAMP(description)
#define TIMESTAMP_STROBE(description)
#define TIMESTAMP_MASTER(description)
#endif

#ifdef TIMESTAMP_RANDOM
#define TS_RANDOM_SECTION(description)	ev_TimeStamp TSRandom((description),__FILE__,__LINE__)
#define TS_RANDOM(description)		TSRandom.Submit((description),__FILE__,__LINE__)
#define TS_RANDOM_STROBE(description)	TSRandom.Submit((description),__FILE__,__LINE__,TRUE)
#define TS_RANDOM_MASTER(description)	TSRandom.MasterSubmit((description),__FILE__,__LINE__)
#else
#define TS_RANDOM_SECTION(description)
#define TS_RANDOM(description)
#define TS_RANDOM_STROBE(description)
#define TS_RANDOM_MASTER(description)
#endif

#endif

#ifndef EV_TIME_LAPSE_HXX
#define EV_TIME_LAPSE_HXX

#include <primitives.h>

#define SECONDS_PER_MINUTE (60)
#define SECONDS_PER_HOUR (SECONDS_PER_MINUTE*60)
#define SECONDS_PER_DAY (SECONDS_PER_HOUR * 24)
#define SECONDS_PER_YEAR (SECONDS_PER_DAY * 365)

class EV_TimeLapse {
	private:
		double Interval;	/* in ev_GetTime() format. This is the number of seconds that should pass
							between the time that this object is constructed (or changed) and when
							DueDate is due */
		double DueDate;		/* Interval+ev_GetTime() at the time of the constructor (or ChangeInterval()) */
		double CalcSeconds(int days=0,int hours=0,int minutes=0,int seconds=0)
		{
			return double(
				seconds + 
				minutes * SECONDS_PER_MINUTE +
				hours * SECONDS_PER_HOUR +
				days * SECONDS_PER_DAY
			);
		}
				
	public:
		void ChangeInterval(double interval) { Interval = interval; DueDate = Interval + ev_GetTime(); }
							/* changes interval and recalculates DueDate based upon the time NOW, and
							the new interval */
		void ChangeInterval(int days=0,int hours=0,int minutes=0,int seconds=0)
			{ ChangeInterval(CalcSeconds(days,hours,minutes,seconds)); }

		void RecalcDueDate() { DueDate = Interval + ev_GetTime(); }

		EV_TimeLapse() { ChangeInterval(365); }
		EV_TimeLapse(const EV_TimeLapse &lapse) :
			Interval(lapse.Interval), DueDate(lapse.DueDate)
		{
		}
			
		~EV_TimeLapse() { Interval = TR_NO_FLOAT; DueDate = TR_NO_FLOAT; }

		int GetDays() { return int(Interval)/SECONDS_PER_DAY; }
		int GetHours() { return (int(Interval)-(GetDays()*SECONDS_PER_DAY))/SECONDS_PER_HOUR; }
		int GetMinutes() { return (int(Interval)-(GetDays()*SECONDS_PER_DAY)-(GetHours()*SECONDS_PER_HOUR))/SECONDS_PER_MINUTE; }
		int GetSeconds() { return (int(Interval)-(GetDays()*SECONDS_PER_DAY)-(GetHours()*SECONDS_PER_HOUR)-(GetMinutes()*SECONDS_PER_MINUTE)); }
		double GetStartTime() { return DueDate - Interval; }
		double GetElapsedTime() { return ev_GetTime() - GetStartTime(); }

};

#endif

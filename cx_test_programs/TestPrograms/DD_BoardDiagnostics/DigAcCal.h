////////////////////////////////////////////////////////////////////////////////////////////////
/*
  Routines to do AC cal experiments with
*/
////////////////////////////////////////////////////////////////////////////////////////////////


	enum TRIGSENSE
	{	POSITIVE,
		NEGATIVE,
	};

	struct Twindow
	{	double startTime;
		double endTime;
	};

	struct Vwindow
	{	double HiV;
		double LoV;
	};

	struct schmooParams
	{
		Vwindow VInterval;
		Twindow TInterval;
		double VstepsOverInterval, 
				TstepsOverInterval;
	};

class DigAcCal
{

public:
	
	void DigAcCal::AcquireEdgesoverInterval 
	(char * chmap, schmooParams scmoop);

	
};


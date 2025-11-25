#include <iostream>
#include <sstream>
#include <assert.h>
#include <math.h>
#include <string.h>
#include "TC_calController.h"
#include "CSCTracer.h"

using namespace std;

CSCTracer calTracer( "tracerCal" );

//##ModelId=40212DAD0109
TC_calController::TC_calController()
{
}

//##ModelId=40212DAD0131
TC_calController::~TC_calController()
{
}

//##ModelId=367775760708
double 
TC_calController::cal_c()
{
	//
	// get rate first, since it will be used in calculations
	//
	m_data.setRate( getFrequency());
	runTracer();
	//
	// first measurement may be much larger than all others
	// because of creation of static tracer object
	// thus we will save it and make it available on the
	// interface, but not use it in the offset calculations
	//
	m_data.setOff1( m_ticks[ 0 ]);
	m_data.setOffset( calculateOffset());
	m_data.setOffsetVariance( calculateOffsetVariance());
	m_data.setOffsetStdDev( calculateOffsetStdDev());

	return( m_data.getRate_d());
}

//##ModelId=707263750708
double 
TC_calController::getRate_c()
{
	return( m_data.getRate_d());
}

//##ModelId=047171720708
double 
TC_calController::getOffset_c()
{
	return( m_data.getOffset_d());
}

//##ModelId=574730570708
double 
TC_calController::getOffsetVariance_c()
{
	return( m_data.getOffsetVariance_d());
}

//##ModelId=4023F2FA0234
double 
TC_calController::getOffsetStdDev_c()
{
	return( m_data.getOffsetStdDev_d());
}

//##ModelId=147171720708
void 
TC_calController::runTracer()
{
	int 	i = 0;
	int	pos = 0;
	string	w;
	char	string1[ 100 ];
	char	string2[ 100 ];
	const char	*c_ptr;
	streambuf 	*ptr_cout_buf;
	streambuf 	*ptr_sout_buf;
	ostringstream	sout;

	ptr_cout_buf = cout.rdbuf();
	assert( ptr_cout_buf );
	ptr_sout_buf = sout.rdbuf();
	assert( ptr_sout_buf );

	calTracer.specify( "M:" );
	calTracer.SetClockSel( CSCTracer::keClkSel_TSC );

	for( i=0 ; i<TRACER_CAL_NUM_LOOPS ; i++ )
	{
		//
		// redirect cout into a string buffer, so we can get at 
		// and store the data
		//
		cout.rdbuf( ptr_sout_buf );
		//
		// grab our measurement
		//
		calTracer.TimeStart( "TRACER_CAL", "IGNORE" );
		calTracer.TimeEnd( "TRACER_CAL", "MEASUREMENT" );
		//
		// return sense of cout
		//
		cout.rdbuf( ptr_cout_buf );
		//
		// get string and c-style pointer to it
		//
		w = sout.str();
		c_ptr = w.c_str();
		//
		// find last use of MEASUREMENT in buffer
		//
		pos = w.rfind( "MEASUREMENT" );
		//
		// get the number after MEASUREMENT
		//
		sscanf( c_ptr+pos, "%s%s", string1, string2 );
		m_ticks[ i ] = atof( string2 );
	}
	
	return;
}

//##ModelId=455770720708
double 
TC_calController::calculateOffset()
{
	int 	i;
	double	sum_ticks = 0;
	double	ave_ticks = 0;
	double 	ave_offset = 0;
	//
	// start at one because i=0 represents, at times
	// the construction of the static tracer object, 
	// thus much larger the the offsets
	//
	for( i=1 ; i<TRACER_CAL_NUM_LOOPS ; i++ )
	{
		sum_ticks += m_ticks[ i ];
	}
	ave_ticks = sum_ticks/( TRACER_CAL_NUM_LOOPS - 1 );
	ave_offset = ave_ticks/m_data.getRate_d();

	return( ave_offset );
}

//##ModelId=075074730708
double 
TC_calController::calculateOffsetVariance()
{
	int	i;
	double	variance = 0;
	double	var_sum = 0;
	double 	offset = m_data.getOffset_d();
	double	rate = m_data.getRate_d();
	//
	// start at one because i=0 represents, at times
	// the construction of the static tracer object, 
	// thus much larger the the offsets
	//
	for( i=1 ; i<TRACER_CAL_NUM_LOOPS ; i++ )
	{
		var_sum += pow( m_ticks[ i ]/rate - offset, 2 );
	}
	variance = var_sum/( TRACER_CAL_NUM_LOOPS - 1 );

	return( variance );
}

//##ModelId=4023F2FA0248
double 
TC_calController::calculateOffsetStdDev()
{
	double 	variance = 0;
	double 	stdDev = 0;

	variance = m_data.getOffsetVariance_d();
	stdDev = sqrt( variance );

	return( stdDev );
}

//##ModelId=7C7202770708
double 
TC_calController::getFrequency()
{
	char	line[ CPUINFO_BUFFER_SIZE ];
	char	data_string[ 100 ];
	double	data = 0;
	double	rate = 0;
	char	*ptr_tok = 0;

	ifstream	finput( "/proc/cpuinfo" );
	assert( finput );
	//
	// find 'cpu MHz' line from file
	//
	finput.getline( line, CPUINFO_BUFFER_SIZE, '\n' );
	while( !finput.eof() && !strstr( line, "cpu MHz" ))
	{
		finput.getline( line, CPUINFO_BUFFER_SIZE, '\n' );
	}
	//
	// check that this isn't file end
	//
	if( finput.eof())
	{
		finput.close();
		cerr << "No 'cpu MHz' in /proc/cpuinfo";
		abort();
	}
	//
	// get the processor speed
	//
	ptr_tok = strstr( line, ":" );
	sscanf( ptr_tok+1, "%s", data_string );
	data = atof( data_string );
	rate = 1000000 * data;		
	finput.close();
	
	return( rate );
}

//##ModelId=4023F2FA0220
double 
TC_calController::getOff1_c()
{
	return( m_data.getOff1_d());
}


/////////////////////////////////////////////////////////////////////////////
// Name:        rts_plot.cpp
// Purpose:     Class to create a plotting object
// Author:      Rick Mancuso
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_PLOT_H
#include <rts_plot.h>
#endif

/**
  
 */ 
RTSPlot::RTSPlot ()
{
}

RTSPlot::~RTSPlot ()
{
}


/*
 * Routine to calculate the histogram bins from an input array
 */
bool RTSPlot::CalculateHistogram (int nbins, float min, float max, float *v1, int i1, float *v2, int nel)
{
    int     i,rnel=nel,rnbins=nbins,ri1=i1;
    float   rmin=min,rmax=max,*rv1=v1,*rv2=v2,rec_d_per_bin;

    // Check if there is a problem
	if(( nel <= 0 ) || ( nbins <= 0 ) || ( max <= min ))
        return(false);

    rec_d_per_bin = (float)nbins/(max - min);

    for( i = 0; i <rnel; i++ ){
    	if (!isnan((*rv1))){
			if(*rv1 < rmin )
				rv2[0]++;
			else if(*rv1 >= rmax )
				rv2[rnbins-1]++;
			else
				rv2[(int)(( *rv1 - rmin)*rec_d_per_bin)]++;
    	}
        rv1+= ri1;
	}
	return (true);
}

/////////////////////////////////////////////////////////////////////////////
// Name:        rts_gnuplot.cpp
// Purpose:     Class to create a gnuplot object
// Author:      Rick Mancuso
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_GNUPLOT_H
#include <rts_gnuplot.h>
#endif
#ifndef RTS_MAIN_H
#include <rts_main.h>
#endif
#ifndef RTS_TIMER_H
#endif
#ifndef RTS_PREFS_H
#include <rts_prefs.h>
#endif
#ifndef SITE_H_
#include "site.h"
#endif
#ifndef TEST_PROGRAM_H_
#include "test_program.h"
#endif
#include <fstream>

using namespace std;

/*
 *
 */ 
RTSGnuplot::RTSGnuplot (MainFrame &frame,  xTestProgram &test_program, RTSPrefs &prefs) //, RTSSiteDataSource &siteDataSource)
:m_frame(frame),
 m_test_program(test_program),
 m_prefs(prefs),
 m_gnuplot_path(wxEmptyString),
// m_siteDataSource(siteDataSource),
 m_gnuplot_ok(true)
{
	m_plot_dir          = m_frame.GetDataDirectory();
	m_trend_plot_path	= wxString::Format("%s/trend.png", m_plot_dir.c_str());
	m_hist_plot_path	= wxString::Format("%s/hist.png",  m_plot_dir.c_str());
	m_gnuplot_path 		= m_frame.WxFindFile(getenv("LTXPATH"), wxEmptyString, "gnuplot440" );

	// Double-check gnuplot binary path
	if (m_gnuplot_path == wxEmptyString){
		m_gnuplot_path = m_frame.GetProgramDirectory() + "./gnuplot440";	// Try backup method
		if (!wxFileExists(m_gnuplot_path)){
			m_gnuplot_path = "/usr/bin/gnuplot";	// Last chance!
			if (!wxFileExists(m_gnuplot_path)){
				fprintf(stderr, "RTS - Can't find path to gnuplot binary\n");
				m_gnuplot_ok = false;
			}
		}
	}

	// Set fonts
	m_gnuplot_font		= "/usr/share/fonts/liberation-mono/LiberationMono-Bold.ttf,8";
	m_gnuplot_save_font = "/usr/share/fonts/liberation-mono/LiberationMono-Regular.ttf,8";

////	cubicSpline ();
}


RTSGnuplot::~RTSGnuplot ()
{
}


/*
 * Write the gnuplot histogram data to two files
 */
void RTSGnuplot::CreateHistogramData (signed int row_id)
{
    bool        temp_plot_all_sites;

    // If All Sites is selected in the combobox, temporarily plot all sites
    temp_plot_all_sites = m_prefs.GetShowAllSites();
    if (!m_prefs.GetShowAllSites() && (m_frame.GetSiteIndex() == m_frame.GetAllSiteIndex())){
        m_prefs.SetShowAllSites(true);
    }

	gnuplotHistogramToLimits(row_id);
	gnuplotHistogramToData  (row_id);

    // Restore Plot All Sites
    m_prefs.SetShowAllSites(temp_plot_all_sites);
}


/*
 * Write the gnuplot trend data to a file
 */
void RTSGnuplot::CreateTrendData (signed int row_id)
{
	FILE       *datafile;
	wxString    file_name;
	float       newScale;
	unsigned int test, run, num_runs;
	unsigned int i, j, num_sites, site;
	bool        first_site_found = false;
 	xTest      *test_ptr=NULL, *first_valid_test_ptr;
	xSite      *site_ptr;
    bool        temp_plot_all_sites;

    // If All Sites is selected in the combobox, temporarily plot all sites
    temp_plot_all_sites = m_prefs.GetShowAllSites();
    if (!m_prefs.GetShowAllSites() && (m_frame.GetSiteIndex() == m_frame.GetAllSiteIndex())){
        m_prefs.SetShowAllSites(true);
    }

	// Get number of sites
	num_sites = m_test_program.GetNumSites() - 1; // subtract one because ALL_SITES data is at the end

	// Write TREND raw data file
	for (i=0; i < num_sites; i++){

        // Write plot data for only the current site
        if (!m_prefs.GetShowAllSites())
            i = m_frame.GetSiteIndex();

        site_ptr = m_test_program.GetSiteRefByNumericOrder(i);	// Get a pointer to the site
        //~ if (!site_ptr)
            //~ return;
        site     = site_ptr->GetSiteNum();						// Get numerical site number
        test_ptr = m_test_program.GetTestByRowAndSiteIdx(row_id, i);		// Get a pointer to the test

		if ((test_ptr != NULL)){
			num_runs = test_ptr->GetRuns();
			if (num_runs != 0){
				file_name = wxString::Format("%s/trend_s%d.dat", m_plot_dir.c_str(), site);
				datafile  = fopen(file_name.c_str(), "w+b");

				if (datafile != NULL){
					// Save first valid site to check all sites for common scale
					if (!first_site_found){
						first_valid_test_ptr = test_ptr;
						first_site_found = true;
					}
					// Check for unit scale mismatch between sites
					if (test_ptr->common_scale != first_valid_test_ptr->common_scale){
						newScale = pow(10.0, first_valid_test_ptr->common_scale - test_ptr->common_scale);

						// Scale run data to match the first site
						float *tmp_data = new float [num_runs];
						for (run = 0; run < num_runs; run++)
							tmp_data[run] = test_ptr->resultAry[run] * newScale;

						fwrite(tmp_data, sizeof(float), num_runs, datafile);

						// Clean-up
						delete []tmp_data;
						tmp_data = NULL;
					}
					else{
						fwrite(&test_ptr->resultAry[0], sizeof(float), num_runs, datafile);
					}
					fflush(datafile);
					fclose(datafile);
				} // datafile was opened properly
			} // num_runs != 0
		} // test_ptr != NULL
        // If only plotting for the current site, break the site loop
        if (!m_prefs.GetShowAllSites())
            break;
	} // site loop

    // Restore Plot All Sites
    m_prefs.SetShowAllSites(temp_plot_all_sites);
}


/*
 * Create TREND png file for specific row of data
 */
bool RTSGnuplot::CreateTrendPict (signed int row_id, wxString file, int plot_type, bool trend_zoom,
									bool show_grid, bool show_mean, bool white_bgnd, bool save_plot)
{
	static FILE *gnuplotter_x11 = NULL;
	FILE 		*gnuplotter  	= NULL;
	FILE 		*datafile;
	wxString 	file_name;
	int 		i, site, lineType;
	bool  		trend_ok;
    bool        temp_plot_all_sites;

	// Exit if gnuplot binary not present
	if (!m_gnuplot_ok)
		return (false);

	// Get gnuplot preferences from GUI
	m_plot_display_type = plot_type;
    m_trend_zoom		= trend_zoom;
	m_plot_white_bgnd 	= white_bgnd;
	m_plot_show_grid  	= show_grid;
	m_trend_show_mean 	= show_mean;

    // If All Sites is selected in the combobox, temporarily plot all sites
    temp_plot_all_sites = m_prefs.GetShowAllSites();
    if (!m_prefs.GetShowAllSites() && (m_frame.GetSiteIndex() == m_frame.GetAllSiteIndex())){
        m_prefs.SetShowAllSites(true);
    }
    
	// Open gnuplot
	if (plot_type == RTS_PLOT_X11){
		/*
		 * For plot type RTS_PLOT_X11, only open one instance so we can reuse
		 * the same window
		 */
		if (gnuplotter_x11 == NULL){
			gnuplotter_x11 = popen(m_gnuplot_path.c_str(), "w");
			if(gnuplotter_x11 == NULL || !wxFileExists(m_gnuplot_path)){
				fprintf(stderr, "*** Error opening gnuplot ***\n");
		//		printStatusBarBottom ("*** Error opening gnuplot ***", SB_ERROR, FALSE, data);
				gnuplotter_x11 = NULL;
				return(false);
			}
		}
		// Create the plot
		trend_ok = gnuplotTrendBackend (row_id, file, gnuplotter_x11, save_plot);
	}
	else{
		gnuplotter = NULL;
		gnuplotter = popen(m_gnuplot_path.c_str(), "w");
		if(gnuplotter == NULL || !wxFileExists(m_gnuplot_path)){
			fprintf(stderr, "*** Error opening gnuplot ***\n");
	//		printStatusBarBottom ("*** Error opening gnuplot ***", SB_ERROR, FALSE, data);
			return(false);
		}

		// Create the plot
		trend_ok = gnuplotTrendBackend (row_id, file, gnuplotter, save_plot);
	}

	if (plot_type != RTS_PLOT_X11)
		pclose (gnuplotter);

    // Restore Plot All Sites
    m_prefs.SetShowAllSites(temp_plot_all_sites);
    
	return (trend_ok);
}


/*
 * Create HISTOGRAM png file for specific row of data
 */
//bool RTSGnuplot::CreateHistogramPNG (long row_id)
bool RTSGnuplot::CreateHistogramPict(signed int row_id, wxString file, int plot_type, bool hist_zoom,
									bool show_grid, bool show_mean, bool white_bgnd, bool save_plot)
{
	FILE 	*gnuplotter = NULL;
	FILE 	*datafile;
	wxString file_name;
	wxSize 	hist_sz;
	float 	lowerRange, upperRange, i_fl;
	int 	i, num_sites, site;
	bool 	no_valid_sites;
	xTest    *test_ptr=NULL, *first_valid_test_ptr/*, *all_sites_test_ptr*/;
	xSite    *site_ptr;
    bool    temp_plot_all_sites;

	// Exit if gnuplot binary not present
	if (!m_gnuplot_ok)
		return (false);

    // If All Sites is selected in the combobox, temporarily plot all sites
    temp_plot_all_sites = m_prefs.GetShowAllSites();
    if (!m_prefs.GetShowAllSites() && (m_frame.GetSiteIndex() == m_frame.GetAllSiteIndex())){
        m_prefs.SetShowAllSites(true);
    }

	// Get size of histogram window
	hist_sz = GetHistPlotSize();

	// Get number of sites
	num_sites 		= m_test_program.GetNumSites() - 1; // subtract one because ALL_SITES data is at the end

	no_valid_sites  = true;

	// Get first valid site in site list
	for (i=0; i < num_sites; i++){
		site_ptr = m_test_program.GetSiteRefByNumericOrder(i);	// Get a pointer to the site
		site     = site_ptr->GetSiteNum();						// Get numerical site number
	 	test_ptr = m_test_program.GetTestByRowAndSiteIdx(row_id, i);		// Get a pointer to the test

		// Find the first site where this test executed
		if (test_ptr != NULL){
			if (test_ptr->GetRuns() != 0){
				first_valid_test_ptr = test_ptr;
				no_valid_sites       = false;
				break;
			}
		}
	}

	// Exit if no valid sites are found
	if (no_valid_sites){
        // Restore Plot All Sites
        m_prefs.SetShowAllSites(temp_plot_all_sites);
		return(false);
    }

	// Get zoom preference to load correct data file
	if (hist_zoom)
		file_name = wxString::Format("%s/hist_zoom.dat", m_plot_dir.c_str());
	else
		file_name = wxString::Format("%s/hist.dat", m_plot_dir.c_str());

	// Make sure .dat file exists
	if (!wxFileExists(file_name)){
        // Restore Plot All Sites
        m_prefs.SetShowAllSites(temp_plot_all_sites);
		return (false);
    }

	// Open gnuplot
	gnuplotter = popen(m_gnuplot_path.c_str(), "w");

	if(gnuplotter == NULL || !wxFileExists(m_gnuplot_path)){
        // Restore Plot All Sites
        m_prefs.SetShowAllSites(temp_plot_all_sites);
        return(false);
    }
	PLOT_DEBUG printf("Opened gnuplot (histogram): %td\n", reinterpret_cast<uintptr_t>(gnuplotter)); // 32_to_64_porting

	/*
	 *  Check if the user wants to save the file or not
	 *  Set terminal type to PNG or JPEG
	 */
	if (save_plot){
		if (plot_type == RTS_PLOT_PNG)
			fprintf(gnuplotter, "set terminal png font \"%s\" nocrop size 400,300; ", m_gnuplot_save_font.c_str());
		else if (plot_type == RTS_PLOT_PDF)
			fprintf(gnuplotter, "set terminal png font \"%s\" nocrop size 380,285; ", m_gnuplot_save_font.c_str());
		else
			fprintf(gnuplotter, "set terminal jpeg font \"%s\" nocrop size 400,300; ", m_gnuplot_save_font.c_str());
	}else{
		if (white_bgnd)
			fprintf(gnuplotter, "set terminal png font \"%s\" nocrop size %d,%d; ", m_gnuplot_font.c_str(), hist_sz.x, hist_sz.y);
		else
			fprintf(gnuplotter, "set terminal png transparent font \"%s\" nocrop size %d,%d; ", m_gnuplot_font.c_str(), hist_sz.x, hist_sz.y);
	}
	PLOT_DEBUG printf("Set histogram terminal\n");

	// HISTOGRAM plot
	if (save_plot)
		if (plot_type == RTS_PLOT_PDF)
			fprintf(gnuplotter, "set title \"HISTOGRAM\"; ");
		else
			fprintf(gnuplotter, "set title \"T%u\\n%.40s\"; ", first_valid_test_ptr->tnum, first_valid_test_ptr->tname.c_str());
	else
		fprintf(gnuplotter, "set title \"HISTOGRAM\"; ");

	fprintf(gnuplotter, "set output \"%s\"; ", file.c_str());
	fprintf(gnuplotter, "set border 3; ");			// displays just xy axis
	fprintf(gnuplotter, "set xtics nomirror; ");
	fprintf(gnuplotter, "set ytics nomirror; ");
	if (hist_sz.x > 150 && hist_sz.y > 125)
		fprintf(gnuplotter, "set xlabel \"%s\"; ", first_valid_test_ptr->units.c_str());
	else
		fprintf(gnuplotter, "unset ytics; ");
//	fprintf(gnuplotter, "set style line 1 lt rgb \"gray\"; ");		/* for limits */
////	fprintf(gnuplotter, "set style data histogram; ");
////	fprintf(gnuplotter, "set style histogram cluster gap 2; ");
	if (hist_sz.x > 200 && hist_sz.y > 125){
		fprintf(gnuplotter, "set key out vert right top samplen 1; ");
	}
	else
		fprintf(gnuplotter, "set key off; ");
	if (hist_sz.x > 125 && hist_sz.y > 100)
		fprintf(gnuplotter, "set xtic rotate by -45 scale 0; ");
	else
		fprintf(gnuplotter, "unset xtics; ");

	if (!m_prefs.GetHistCurveFit())
		fprintf(gnuplotter, "set style fill solid 1.0 border -1; ");
	else{
		fprintf(gnuplotter, "set style fill transparent solid 0.50 noborder; ");
		fprintf(gnuplotter, "set style function filledcurves y1=0; ");
//		fprintf(gnuplotter, "set samples 64; ");
		fprintf(gnuplotter, "set samples 32; ");
//		fprintf(gnuplotter, "invsqrt2pi = 0.398942280401433 ;");
//		fprintf(gnuplotter, "normal(x,mu,sigma)=sigma<=0?1/0:invsqrt2pi/sigma*exp(-0.5*((x-mu)/sigma)**2); ");
//		fprintf(gnuplotter, "Gauss(x,mu,sigma) = 1./(sigma*sqrt(2*pi)) * exp( -(x-mu)**2 / (2*sigma**2) ) ;");
	}
//	fprintf(gnuplotter, "set parametric; ");
//	fprintf(gnuplotter, "set trange [0:%lu]; ", data->statsData[site][rowID-1].runs);
	if (show_grid)
		fprintf(gnuplotter, "set grid; ");

	if (hist_zoom){
//		if(data->statsData[site][rowID-1].min == 0 &&
//		   data->statsData[site][rowID-1].max == 0)
//			fprintf(gnuplotter, "set yrange [-1:1]; ");
	}

//	fprintf(gnuplotter, "f(x) = (1)/(sqrt(2*pi*%f**2)) * exp(-(x-%f)**2/(2*%f**2));", data->statsData[site][rowID-1].std, data->statsData[site][rowID-1].mean, data->statsData[site][rowID-1].std);
//	plot 'data1' using 0:2:(1.0):xtic(1) with boxes, '' using 0:3:(0.75):xtic(1) with boxes

//	fprintf(gnuplotter, "set boxwidth 0.9 relative;");
////	fprintf(gnuplotter, "plot '%s' using 2:xtic(1) title 'S%d'", fileName, site);
	if (no_valid_sites){
		fprintf(gnuplotter, "set xrange[-1:1];");
		fprintf(gnuplotter, "set yrange[-1:1];");
		fprintf(gnuplotter, "plot 1/0 notitle ");
	}
	else{
		if (m_prefs.GetHistCurveFit() || m_prefs.GetHistCDF())
			fprintf(gnuplotter, "everyother(col)=(int(column(col))%%10==0) ? stringcolumn(1):\"\"; ");  //SPR 161389
		else
			fprintf(gnuplotter, "everyother(col)=(int(column(col))%%2==0) ? stringcolumn(1):\"\"; ");   //SPR 161389

		// Get a pointer to the test in All Sites
		//all_sites_test_ptr = m_test_program.GetTestByRowAndSiteIdx(row_id, m_frame.GetAllSiteIndex());

	 	// Start building the plot command
		for (i=0; i < num_sites; i++){
            // Plot histogram for only the current site
            if (!m_prefs.GetShowAllSites())
                i = m_frame.GetSiteIndex();

			site_ptr = m_test_program.GetSiteRefByNumericOrder(i);	// Get a pointer to the site
			site     = site_ptr->GetSiteNum();						// Get numerical site number
		 	test_ptr = m_test_program.GetTestByRowAndSiteIdx(row_id, i);		// Get a pointer to the test

			// Find the first site where this test executed
			if (test_ptr != NULL){
				if (test_ptr->GetRuns() != 0){
					PLOT_DEBUG printf("Found first histogram site: %d\n", site);
		//			fprintf(gnuplotter, "plot '%s' using 2:xtic(everyother(0)) title 'S%d' with boxes", fileName, site);
					if (m_prefs.GetHistCurveFit())
						//						fprintf(gnuplotter, "plot [%f:%f] [0:2] Gauss (x, %f, %f) title 'S%d' lc %d",
						//						fprintf(gnuplotter, "plot [%f:%f] [0:2] normal (x, %f, %f) title 'S%d' with filledcurves fs solid 1.0 lc %d",
						//								all_sites_test_ptr->min, all_sites_test_ptr->max, test_ptr->mean, test_ptr->std, site, site);
												fprintf(gnuplotter, "plot '%s' using %d:xtic(everyother(0)) smooth cumulative title 'S%d' with lines lc %d",
														file_name.c_str(), i+2, site, site);
					// CDF (Cumulative Distribution Function)
					else if (m_prefs.GetHistCDF()){
						fprintf(gnuplotter, "plot '%s' using 1:%d title 'S%d' with lines lc %d lw 2",
								file_name.c_str(), i+2, site, site);
					}
					else
						fprintf(gnuplotter, "plot '%s' using %d:xtic(everyother(0)) title 'S%d' with boxes lc %d",
								file_name.c_str(), i+2, site, site);
					break;
				}
			}
            if (!m_prefs.GetShowAllSites())
                break;
		}

		// Plot remainder of site data
        if (m_prefs.GetShowAllSites()){
            for (i++; i < num_sites; i++){
                site_ptr = m_test_program.GetSiteRefByNumericOrder(i);	// Get a pointer to the site
                site     = site_ptr->GetSiteNum();						// Get numerical site number
                test_ptr = m_test_program.GetTestByRowAndSiteIdx(row_id, i);		// Get a pointer to the test
                PLOT_DEBUG printf("Next histogram site: %d\n", site);

                // Make sure the test ran successfully
                if (test_ptr != NULL){
                    if (test_ptr->GetRuns() != 0){
            //			fprintf(gnuplotter, ", '%s' using %d:xtic(1) title 'S%d' with boxes",
                        if (m_prefs.GetHistCurveFit())
    //						fprintf(gnuplotter, ", Gauss (x, %f, %f) title 'S%d' lc %d",
    //						fprintf(gnuplotter, ", normal (x, %f, %f) title 'S%d' with filledcurves fs solid 1.0 lc %d",
    //								test_ptr->mean, test_ptr->std, site, site);
                            fprintf(gnuplotter, ", '%s' using %d:xtic(everyother(0)) smooth cumulative title 'S%d' with lines lc %d",
                                    file_name.c_str(), i+2, site, site);
                        // CDF (Cumulative Distribution Function)
                        else if (m_prefs.GetHistCDF()){
                            fprintf(gnuplotter, ", '%s' using 1:%d title 'S%d' with lines lc %d lw 2",
                                    file_name.c_str(), i+2, site, site);
                        }
                        else
                            fprintf(gnuplotter, ", '%s' using %d:xtic(everyother(0)) title 'S%d' with boxes lc %d",
                                    file_name.c_str(), i+2, site, site);
                    }
                }
        //		fprintf(gnuplotter, ", f(x) notitle with lines 1");
        ////		fprintf(gnuplotter, ", '%s' using %d:xtic(1) title 'S%d'",
        ////		                       fileName, i+2, site);
            }
        }
	}
	fprintf(gnuplotter, "\n");
	PLOT_DEBUG printf("Finished building plot command (histogram)\n");
	fflush (gnuplotter);
	PLOT_DEBUG printf("Flushed gnuplot (histogram)\n");
	pclose (gnuplotter);
	PLOT_DEBUG printf("Closed gnuplot (histogram)\n");

    // Restore Plot All Sites
    m_prefs.SetShowAllSites(temp_plot_all_sites);

	return (true);
}


/*
 * Display the histogram png
 * If the plot window size is too small, don't display
 */
void RTSGnuplot::DisplayHistogram (signed int row_id)
{
	wxImage 	hist_img;
	wxString 	hist_path;
	wxSize		trend_sz, hist_sz;

	// Exit if gnuplot binary not present
	if (!m_gnuplot_ok)
		return;

	// Determine the plot size
	m_frame.GetWindowSizes(trend_sz, hist_sz);

	// HISTOGRAM
	if ((hist_sz.x > (m_frame.GetMinPlotSize())) && (hist_sz.y > (m_frame.GetMinPlotSize()))) {
		if (row_id != -1) {
//			hist_img.Destroy();
			hist_path = GetHistogramPlot();
			hist_img.LoadFile(hist_path, wxBITMAP_TYPE_PNG);

			// Display image
			wxBitmap bm(hist_img);
			if (bm.IsOk()) {
				m_frame.SetHistogramVisible(true);
				m_frame.ShowHistogram(true);
				m_frame.SetHistogramBitmap(bm);
			}
		}
		else {
			m_frame.SetHistogramVisible(false);
			m_frame.ShowHistogram(false);
		}
	} else {
		// Pane too small, don't display image
		m_frame.SetHistogramVisible(false);
		m_frame.ShowHistogram(false);
	}
}


/*
 *
 */
void RTSGnuplot::DisplayTrend (signed int row_id)
{
	wxImage 	trend_img;
	wxString 	trend_path;
	wxSize		trend_sz, hist_sz;

	// Determine the plot size
	m_frame.GetWindowSizes(trend_sz, hist_sz);

	// TREND
	if ((trend_sz.x > (m_frame.GetMinPlotSize())) && (trend_sz.y > (m_frame.GetMinPlotSize()))) {
		if (row_id != -1) {
//			trend_img.Destroy();
			trend_path = GetTrendPlot();
			trend_img.LoadFile(trend_path, wxBITMAP_TYPE_PNG);

			// Display image
			wxBitmap bm(trend_img);
			if (bm.IsOk()) {
				m_frame.SetTrendVisible(true);
				m_frame.ShowTrend(true);
				m_frame.SetTrendBitmap(bm);
			}
		}
		else {
			m_frame.SetTrendVisible(false);
			m_frame.ShowTrend(false);
		}
	} else {
		// Pane too small, don't display image
		m_frame.SetTrendVisible(false);
		m_frame.ShowTrend(false);
	}

}


/*
 * -- GNUPLOT BACKEND --
 * Common plot routine to create the Trend pict.
 * For threaded/non-threaded, internal and external launch
 */
bool RTSGnuplot::gnuplotTrendBackend (signed int row_id, const wxString &file_dest, FILE *gnuplotter, bool save_plot)
{
	wxString 		trend_data_file;
	float 			lowerRange, upperRange, i_fl, limitMult, lowLimitMult[2], highLimitMult[2], limitRange;
	unsigned int  	i, num_sites, site, lineColor, firstValidSiteIdx;
	unsigned int 	idx, runNum, nanCount;
	bool 			no_valid_sites;
	wxSize			trend_sz;
 	xTest 		   *test_ptr=NULL, *first_valid_test_ptr;
	xSite 		   *site_ptr;

	// Exit if gnuplot binary not present
	if (!m_gnuplot_ok)
		return (false);

	limitMult = 0.05;	// For setting yrange 5% above/below the limits

	lowLimitMult [0] = 1.0 + limitMult;
	lowLimitMult [1] = 1.0 - limitMult;
	highLimitMult[0] = 1.0 - limitMult;
	highLimitMult[1] = 1.0 + limitMult;

	// Get size of trend window
	trend_sz = GetTrendPlotSize();

	/* Data is stored in array starting at 0 */
//	idx = data->rowID - 1;

	// Get first site in site list
////	firstValidSiteIdx = 0;		// Just in case we don't find any valid sites
	no_valid_sites      = true;

	// Get number of sites
	num_sites = m_test_program.GetNumSites() - 1; // subtract one because ALL_SITES data is at the end

	// Get first valid site in site list
	for (i=0; i < num_sites; i++){
        
        // Get plot data for only the current site
        if (!m_prefs.GetShowAllSites())
            i = m_frame.GetSiteIndex();

        site_ptr = m_test_program.GetSiteRefByNumericOrder(i);	// Get a pointer to the site
        //~ if (!site_ptr);
            //~ return(false);
        site     = site_ptr->GetSiteNum();						// Get numerical site number
	 	test_ptr = m_test_program.GetTestByRowAndSiteIdx(row_id, i);		// Get a pointer to the test

		// Find the first site where this test executed
//		if (test_ptr != NULL && m_siteDataSource.SiteIsViewable(site-1)){
		if (test_ptr != NULL){
			if (test_ptr->GetRuns() != 0){
				first_valid_test_ptr = test_ptr;
				no_valid_sites       = false;
				break;
			}
		}
        if (!m_prefs.GetShowAllSites())
            break;
	}

	// Exit if no valid sites are found
	if (no_valid_sites)
		return (false);

	/* Check to see if all results are NaN (can't plot) */
//	nanCount = 0;
//	for (runNum=0; runNum<data->statsData[site][idx].runs; runNum++){
//		if (isnan(data->statsData[site][idx].results[runNum]))
//			nanCount++;
//	}
//	if (nanCount == data->statsData[site][idx].runs)
//		fprintf(gnuplotter, "set yrange[-1:1];");

	/*
	 *  Check if the user wants to save the file or not
	 *  Set terminal type to PNG or JPEG
	 */

	// If it's a live gnuplot window (X11 or WXT) then reset the terminal
	// Else set output destination
	if (m_plot_display_type == RTS_PLOT_X11)
		fprintf(gnuplotter, "reset;");
	else
		fprintf(gnuplotter, "set output \"%s\"; ", file_dest.c_str());

	// Set terminal type
	if (save_plot){
		if (m_plot_display_type == RTS_PLOT_PNG)
			fprintf(gnuplotter, "set terminal png font \"%s\" nocrop size 400,300; ", m_gnuplot_save_font.c_str());
		else if (m_plot_display_type == RTS_PLOT_PDF)
			fprintf(gnuplotter, "set terminal png font \"%s\" nocrop size 380,285; ", m_gnuplot_save_font.c_str());
		else if (m_plot_display_type == RTS_PLOT_JPG)
			fprintf(gnuplotter, "set terminal jpeg font \"%s\" nocrop size 400,300; ", m_gnuplot_save_font.c_str());
	}else{
		if (m_plot_display_type == RTS_PLOT_X11)
			fprintf(gnuplotter, "set terminal x11; ");
		else{
			if (m_plot_white_bgnd)
				fprintf(gnuplotter, "set terminal png font \"%s\" nocrop size %d,%d; ", m_gnuplot_font.c_str(), trend_sz.x, trend_sz.y);
			else
				fprintf(gnuplotter, "set terminal png transparent font \"%s\" nocrop size %d,%d; ", m_gnuplot_font.c_str(), trend_sz.x, trend_sz.y);
		}
	}

	// Set plot title
	if (save_plot){
		if (m_plot_display_type == RTS_PLOT_PDF)
			fprintf(gnuplotter, "set title \"TREND\"; ");
		else
			fprintf(gnuplotter, "set title \"T%u\\n%.40s\"; ", first_valid_test_ptr->tnum, first_valid_test_ptr->tname.c_str());
	}
	else
		fprintf(gnuplotter, "set title \"TREND\"; ");

	// Set plot attributes
	fprintf(gnuplotter, "set border 3; ");						// display just xy axis (top/bottom)
	fprintf(gnuplotter, "set xtics nomirror; ");
	fprintf(gnuplotter, "set ytics nomirror; ");
	if (trend_sz.x > 100 && trend_sz.y > 100)
		fprintf(gnuplotter, "set xtic rotate by -45 scale 0; ");
	else
		fprintf(gnuplotter, "unset xtics; ");
	if (trend_sz.x > 125 && trend_sz.y > 125)
		fprintf(gnuplotter, "set xlabel \"runs\"; ");
	else
		fprintf(gnuplotter, "unset ytics; ");
	if (trend_sz.x > 200 && trend_sz.y > 125){
		fprintf(gnuplotter, "set ylabel \"%s\"; ", first_valid_test_ptr->units.c_str());
		fprintf(gnuplotter, "set key out vert right top samplen 1; ");
	}
	else
		fprintf(gnuplotter, "set key off; ");
	fprintf(gnuplotter, "set style line 1 lt 1 lw 2 lc rgb \"#C80A0A\"; ");		// for limits
	fprintf(gnuplotter, "set samples 25; ");
	fprintf(gnuplotter, "set datafile missing \"NaN\"; ");
//	fprintf(gnuplotter, "set datafile nofpe_trap; ");		// Don't handle floating-point exceptions (for speed)

	// Display grid
	if (m_plot_show_grid)
		fprintf(gnuplotter, "set grid; ");

	// Error checking for certain plot conditions
	if ((first_valid_test_ptr->GetRuns() == 1) || (no_valid_sites))
		fprintf(gnuplotter, "set xrange [-1:1]; ");
	if (m_trend_zoom){
		if(first_valid_test_ptr->min == first_valid_test_ptr->max){
			fprintf(gnuplotter, "set yrange [%f:%f]; ", first_valid_test_ptr->min-1.0,
														first_valid_test_ptr->max+1.0 );
		}
	}

	// PLOT WITH LIMITS
	if ((!m_trend_zoom) || (m_plot_display_type == RTS_PLOT_X11)){

		/*
		 * Set YRANGE
		 * Add 5% buffer from extent of limits
		 * If plot type is X11 (live gnuplot window), then don't scale to limits -- let gnuplot autoscale
		 */
		if (m_plot_display_type != RTS_PLOT_X11){
			// Both limits valid
			if ((!first_valid_test_ptr->hlimFlag) && (!first_valid_test_ptr->llimFlag)){
				limitRange = fabs(first_valid_test_ptr->hlim - first_valid_test_ptr->llim);

				// If both limits are the same value
				if (limitRange < 0.0001){
					if (first_valid_test_ptr->llim < 0.001){
						fprintf(gnuplotter, "set yrange [-1:1]; ");
					}
					else{
						fprintf(gnuplotter, "set yrange [%f:%f]; ", first_valid_test_ptr->llim * lowLimitMult [signOf(first_valid_test_ptr->llim)],
																	first_valid_test_ptr->hlim * highLimitMult[signOf(first_valid_test_ptr->hlim)]);
					}
				}
				else{
					fprintf(gnuplotter, "set yrange [%f:%f]; ", first_valid_test_ptr->llim - (limitRange * limitMult),
																first_valid_test_ptr->hlim + (limitRange * limitMult));
				}
			}
			// Lower limit valid
			else if ((first_valid_test_ptr->hlimFlag) && (!first_valid_test_ptr->llimFlag)){
				limitRange = fabs(first_valid_test_ptr->max - first_valid_test_ptr->llim);
				fprintf(gnuplotter, "set yrange [%f:]; ", first_valid_test_ptr->llim - (limitRange * limitMult));
			}
			// Upper limit valid
			else if ((!first_valid_test_ptr->hlimFlag) && (first_valid_test_ptr->llimFlag)){
				limitRange = fabs(first_valid_test_ptr->hlim - first_valid_test_ptr->min);
				fprintf(gnuplotter, "set yrange [:%f]; ", first_valid_test_ptr->hlim + (limitRange * limitMult));
			}
			// No limits valid
			else {
				// Limits aren't valid.  Let yrange autoscale to data
				printf("no limits valid\n");
			}
		}

		// Set linetype starting with #1 (red)
////		lineType = 1;
		lineColor = site;

		if (no_valid_sites)
			fprintf(gnuplotter, "plot 1/0 notitle ");
		else
		{
			// Plot first valid site
			trend_data_file = wxString::Format("%s/trend_s%d.dat", m_plot_dir.c_str(), site);
			fprintf(gnuplotter, "plot '%s' binary array=%u  with lines lt 1 lc %d lw 2 title 'S%d'",
									trend_data_file.c_str(), first_valid_test_ptr->GetRuns(), lineColor, site);

            if (m_prefs.GetShowAllSites()){
                // Plot remaining site data
                for (i=0; i < num_sites; i++){
                    site_ptr = m_test_program.GetSiteRefByNumericOrder(i);	// Get a pointer to the site
                    site     = site_ptr->GetSiteNum();						// Get numerical site number
                    test_ptr = m_test_program.GetTestByRowAndSiteIdx(row_id, i);		// Get a pointer to the test

                    // Make sure the test is valid and wasn't the first one we already plotted
                    //~ if ((test_ptr != NULL) && (first_valid_test_ptr != test_ptr)
                                           //~ && (m_siteDataSource.SiteIsViewable(site-1))){
                    if ((test_ptr != NULL) && (first_valid_test_ptr != test_ptr)){
                        if (test_ptr->GetRuns() != 0){
                            lineColor = site;

    //						trend_data_file = m_frame.GetDataDirectory() + "/trend_s" + site + ".dat";
                            trend_data_file = wxString::Format("%s/trend_s%d.dat", m_plot_dir.c_str(), site);
                            fprintf(gnuplotter, ", '%s' binary array=%u  with lines lt 1 lc %d lw 2 title 'S%d'",
                                                    trend_data_file.c_str(), test_ptr->GetRuns(), lineColor, site);
                        }
                    }
                }
            }
		}
		/*
		 * Add limits on top of data
		 */
		// Both limits valid
////		site = data->siteList[firstValidSiteIdx];		// Use the first site for limits scaling

		if ((!first_valid_test_ptr->hlimFlag) && (!first_valid_test_ptr->llimFlag)){
			fprintf(gnuplotter, ", %f with points pt 7 lc rgbcolor \"black\" notitle", first_valid_test_ptr->hlim);
////		fprintf(gnuplotter, ", %f with points pt 7 ps 1 lc rgb \"#C80A0A\" notitle", data->statsData[site][idx].hlim);
			fprintf(gnuplotter, ", %f with points pt 7 ps 1 lc rgbcolor \"black\" notitle", first_valid_test_ptr->llim);
//			fprintf(gnuplotter, ", %f with lines ls 1 notitle", data->statsData[site][idx].hlim);
//			fprintf(gnuplotter,    ", %f with lines ls 1 notitle", data->statsData[site][idx].llim);
		}
		// Lower limit valid
		else if ((first_valid_test_ptr->hlimFlag) && (!first_valid_test_ptr->llimFlag)){
			fprintf(gnuplotter,    ", %f with points pt 7 ps 1 lc rgbcolor \"black\" notitle", first_valid_test_ptr->llim);
//			fprintf(gnuplotter, ", %f with lines ls 1 notitle", data->statsData[site][idx].llim);
		}
		// Upper limit valid
		else if ((!first_valid_test_ptr->hlimFlag) && (first_valid_test_ptr->llimFlag)){
			fprintf(gnuplotter, ", %f with points pt 7 lc rgbcolor \"black\" notitle", first_valid_test_ptr->hlim);
//			fprintf(gnuplotter, ", %f with lines ls 1 notitle", data->statsData[site][idx].hlim);
		}
		// No limits valid
		else{
		}

	// PLOT JUST DATA (NO LIMITS)
	}else{
		if (no_valid_sites){
			fprintf(gnuplotter, "set xrange[-1:1];");
			fprintf(gnuplotter, "set yrange[-1:1];");
			fprintf(gnuplotter, "plot 1/0 notitle ");
		}
		else{
			// Plot first valid site
			lineColor = site;
			trend_data_file = wxString::Format("%s/trend_s%d.dat", m_plot_dir.c_str(), site);
			fprintf(gnuplotter, "plot '%s' binary array=%u  with lines lt 1 lc %d lw 2 title 'S%d'",
									trend_data_file.c_str(), first_valid_test_ptr->GetRuns(), lineColor, site);

            if (m_prefs.GetShowAllSites()){
                // Plot remaining site data
                for (i=0; i < num_sites; i++){
                    site_ptr = m_test_program.GetSiteRefByNumericOrder(i);	// Get a pointer to the site
                    site     = site_ptr->GetSiteNum();						// Get numerical site number
                    test_ptr = m_test_program.GetTestByRowAndSiteIdx(row_id, i);		// Get a pointer to the test

                    // Make sure the test is valid and wasn't the first one we already plotted
                    //~ if ((test_ptr != NULL) && (first_valid_test_ptr != test_ptr)
                                           //~ && (m_siteDataSource.SiteIsViewable(site-1))){
                    if ((test_ptr != NULL) && (first_valid_test_ptr != test_ptr)){
                        if (test_ptr->GetRuns() != 0){
                            lineColor = site;

                            trend_data_file = wxString::Format("%s/trend_s%d.dat", m_plot_dir.c_str(), site);
                            fprintf(gnuplotter, ", '%s' binary array=%u  with lines lt 1 lc %d lw 2 title 'S%d'",
                                                    trend_data_file.c_str(), test_ptr->GetRuns(), lineColor, site);
                        }
                    }
                }
            }
		}
	}

	// Plot mean (on top) if applicable
	if(m_trend_show_mean){
		for (i=0; i < num_sites; i++){
            // Plot mean for only the current site
            if (!m_prefs.GetShowAllSites())
                i = m_frame.GetSiteIndex();

			site_ptr = m_test_program.GetSiteRefByNumericOrder(i);	// Get a pointer to the site
			site     = site_ptr->GetSiteNum();						// Get numerical site number
		 	test_ptr = m_test_program.GetTestByRowAndSiteIdx(row_id, i);		// Get a pointer to the test

		 	lineColor = site;
			if (test_ptr != NULL){
			//~ if ((test_ptr != NULL) && (m_siteDataSource.SiteIsViewable(site-1))){
				if (test_ptr->GetRuns() != 0)
					fprintf(gnuplotter, ", %f with lines lt 1 lc %d notitle", test_ptr->mean, lineColor);
			}
        // If only plotting for the current site, break the site loop
        if (!m_prefs.GetShowAllSites())
            break;
		}
	}
	fprintf(gnuplotter, "\n");
	fflush (gnuplotter);

	return (true);
}


/*
 * -- GNUPLOT HISTOGRAM TO LIMITS --
 * Common plot routine for threaded/non-threaded, internal and external launch
 */
bool RTSGnuplot::gnuplotHistogramToLimits (signed int row_id)
{
	FILE *gnuplotter;
	FILE *datafile;
	wxString file_name;
	float lower_range, upper_range, i_fl, limit_mult, low_limit_mult[2], high_limit_mult[2];
	float hist_min, hist_max, x_val, x_step, new_scale;
	float **hist_array = NULL;
	int i, x, idx, /*site,*/ site_idx, num_sites, first_site, first_valid_site_idx, siteloop, hist_bins/*, ret_val*/;
	unsigned int test, run;
	bool first_site_found = false;
 	xTest *test_ptr=NULL, *first_valid_test_ptr;
	//xSite *site_ptr;

	limit_mult = 0.05;	// For setting range 5% above/below the limits

	low_limit_mult [0] = 1.0 + limit_mult;
	low_limit_mult [1] = 1.0 - limit_mult;
	high_limit_mult[0] = 1.0 - limit_mult;
	high_limit_mult[1] = 1.0 + limit_mult;

	/* ******************************* */
	/* Write HISTOGRAM ascii data file */
	if (m_prefs.GetHistCDF())
		hist_bins = 100;
	else
		hist_bins = 20;

	// Get number of sites
	num_sites = m_test_program.GetNumSites() - 1; // subtract one because ALL_SITES data is at the end

	// hist_array [sites][histBins]
	hist_array = new float*[num_sites];
	if (hist_array == NULL){
//		printStatusBarBottom ("Histogram could not be allocated", SB_ERROR, FALSE, data);
		fprintf(stderr, "RTS - *** Histogram could not be allocated ***\n");
		return (false);
	}

	for (i=0; i<num_sites; i++){
		hist_array[i] = new float[hist_bins];
		if (hist_array[i] == NULL){
//			printStatusBarBottom ("Histogram could not be allocated", SB_ERROR, FALSE, data);
			fprintf(stderr, "RTS - *** Histogram could not be allocated ***\n");
			return (false);
		}
	}

	// Loop through sites
	for (i=0; i < num_sites; i++){
		//site_ptr = m_test_program.GetSiteRefByNumericOrder(i);	// Get a pointer to the site
		//site     = site_ptr->GetSiteNum();						// Get numerical site number
	 	test_ptr = m_test_program.GetTestByRowAndSiteIdx(row_id, i);		// Get a pointer to the test

		// Make sure the test exists on this site
		if (test_ptr != NULL){

			// Save first valid site to check all sites for common scale
			if (!first_site_found){
				first_valid_test_ptr = test_ptr;
				first_site_found = true;
			}

			// Zero histogram array
			for (x=0; x < hist_bins; x++)
				hist_array[i][x] = 0.0;

			// Make sure test exists on this site (fast binning)
			if (test_ptr->GetRuns() != 0){
				/*
				 *  Correct any unit scale mismatch between sites.
				 *  i.e.  Site 1 is dlog'd in volts, Site 2 is in millivolts
				 */
				// Save first valid site to check all sites for common scale
				if (!first_site_found){
					first_valid_test_ptr = test_ptr;
					first_site_found = true;
				}

				// UNIT SCALE MISMATCH BETWEEN SITES
				if (test_ptr->common_scale != first_valid_test_ptr->common_scale){

					new_scale = pow(10.0, first_valid_test_ptr->common_scale - test_ptr->common_scale);

					// Scale run data to match the first site
					float *tmp_data = new float [test_ptr->GetRuns()];
					for (run = 0; run < test_ptr->GetRuns(); run++)
						tmp_data[run] = test_ptr->resultAry[run] * new_scale;

					// Calculate histogram endpoints
					if (test_ptr->llimFlag)
						hist_min  = test_ptr->min  * new_scale;
					else
						hist_min  = test_ptr->llim * new_scale;

					if (test_ptr->hlimFlag)
						hist_max  = test_ptr->max  * new_scale;
					else
						hist_max  = test_ptr->hlim * new_scale;

					// Last check to see if upper and lower limits are the same
					if (hist_min == hist_max){
//						printf("Hist limits match-test# %lu\n", data->statsData[data->siteList[first_valid_site_idx]][test].tnum);
						if (hist_min == 0.0){
							hist_min = -1.0;
							hist_max =  1.0;
						}
						else{
							if (test_ptr->llimFlag)
								hist_min = test_ptr->min  * low_limit_mult  [signOf(test_ptr->min)];
							else
								hist_min = test_ptr->llim * low_limit_mult  [signOf(test_ptr->llim)];
							if (test_ptr->hlimFlag)
								hist_max = test_ptr->max  * high_limit_mult [signOf(test_ptr->max)];
							else
								hist_max = test_ptr->hlim * high_limit_mult [signOf(test_ptr->hlim)];
						}
					}

					// Calculate histogram
					/*ret_val =*/ CalculateHistogram (hist_bins, hist_min, hist_max, tmp_data, 1,
												hist_array[i], test_ptr->GetRuns());
					// Clean-up
					delete []tmp_data;
					tmp_data = NULL;
				}

					// NO SCALE MISMATCH BETWEEN SITES
				else{
					// Calculate histogram endpoints
					if (test_ptr->llimFlag)
						hist_min  = test_ptr->min;
					else
						hist_min  = test_ptr->llim;

					if (test_ptr->hlimFlag)
						hist_max  = test_ptr->max;
					else
						hist_max  = test_ptr->hlim;

					// Last check to see if upper and lower limits are the same
					if (hist_min == hist_max){
//						printf("RTS - Hist limits match-test# %lu\n", test_ptr->tnum);
						if (hist_min == 0.0){
							hist_min = -1.0;
							hist_max =  1.0;
						}
						else{
							if (test_ptr->llimFlag)
								hist_min = test_ptr->min  * low_limit_mult  [signOf(test_ptr->min)];
							else
								hist_min = test_ptr->llim * low_limit_mult  [signOf(test_ptr->llim)];
							if (test_ptr->hlimFlag)
								hist_max = test_ptr->max  * high_limit_mult [signOf(test_ptr->max)];
							else
								hist_max = test_ptr->hlim * high_limit_mult [signOf(test_ptr->hlim)];
						}
					}

					// Calculate histogram
					/*ret_val =*/ CalculateHistogram (hist_bins, hist_min, hist_max, &test_ptr->resultAry[0], 1,
												hist_array[i], test_ptr->GetRuns());
				} // no scale mismatch
			} // num_runs != 0
		} // test_ptr != NULL
	} // site loop

	// CDF (Cumulative Distribution Function)
	if (m_prefs.GetHistCDF()){
		for (site_idx=0; site_idx < num_sites; site_idx++){
			for (x=1; x < hist_bins; x++){
				hist_array[site_idx][x] += hist_array[site_idx][x-1];
			}
		}
	}

	// WRITE histogram data file
	file_name = wxString::Format("%s/hist.dat", m_plot_dir.c_str());

	datafile = fopen(file_name.c_str(), "w+");

	if (datafile != NULL){
		x_step = (hist_max - hist_min)/(hist_bins-1);

		for (x=0; x < hist_bins; x++){
			x_val = hist_min + (x*x_step);
			if (x_val > 1.0 || x_val < -1.0)
				fprintf(datafile, "%.1f ", x_val);
			else
				fprintf(datafile, "%.3f ", x_val);
			for (siteloop = 0; siteloop < num_sites; siteloop++)
				fprintf(datafile, "%f ", hist_array[siteloop][x]);
			fprintf(datafile, "\n");
		}
		fflush(datafile);
		fclose(datafile);
	}
	else
		printf("*** Couldn't write Histogram data file ***\n");

	// Free memory
	for (i = 0; i < num_sites; i++){
		if (hist_array[i]){
			delete [] hist_array[i];
			hist_array[i] = NULL;
		}
	}
	if (hist_array){
		delete [] hist_array;
		hist_array = NULL;
	}

	if (datafile == NULL)
		return (false);
	else
		return (true);
}


/*
 * -- GNUPLOT HISTOGRAM TO DATA --
 * Common plot routine for threaded/non-threaded, internal and external launch
 */
bool RTSGnuplot::gnuplotHistogramToData (signed int row_id)
{
	FILE *gnuplotter;
	FILE *datafile;
	wxString file_name;
	float lower_range, upper_range;
	int i, x, idx, hist_bins, /*site,*/ num_sites, first_site, first_valid_site_idx, site_idx/*, ret_val*/;
	unsigned int test, run, max_tests;
	float x_val, x_step, new_scale, std_mult, limit_mult, low_limit_mult[2], high_limit_mult[2];
	float hist_min, hist_max, min_mean, max_mean;
	float **hist_array = NULL;
	bool first_site_found = false;
 	xTest *test_ptr=NULL, *first_valid_test_ptr;
	//xSite *site_ptr;

	limit_mult = 0.05;	// For setting range 5% above/below the limits

	low_limit_mult [0] = 1.0 + limit_mult;
	low_limit_mult [1] = 1.0 - limit_mult;
	high_limit_mult[0] = 1.0 - limit_mult;
	high_limit_mult[1] = 1.0 + limit_mult;

	/* ******************************* */
	/* Write HISTOGRAM ascii data file */
	if (m_prefs.GetHistCDF())
		hist_bins = 100;
	else
		hist_bins = 32;
	std_mult  = 3.5;

	// Get number of sites
	num_sites = m_test_program.GetNumSites() - 1; // subtract one because ALL_SITES data is at the end

	// hist_array [sites][hist_bins]
	hist_array = new float*[num_sites];
	if (hist_array == NULL){
//		printStatusBarBottom ("Histogram could not be allocated", SB_ERROR, FALSE, data);
		fprintf(stderr, "RTS - *** Histogram could not be allocated ***\n");
		return(false);
	}

	for (i=0; i<num_sites; i++){
		hist_array[i] = new float[hist_bins];
		if (hist_array[i] == NULL){
//			printStatusBarBottom ("Histogram could not be allocated", SB_ERROR, FALSE, data);
			fprintf(stderr, "RTS - *** Histogram could not be allocated ***\n");
			return(false);
		}
	}

	min_mean  = 0.0;
	max_mean  = 0.0;

	// First find minimum mean and maximum mean over all sites
	for (i=0; i < num_sites; i++){

        // Calculate histogram for only the current site
        if (!m_prefs.GetShowAllSites())
            i = m_frame.GetSiteIndex();
            
		//site_ptr = m_test_program.GetSiteRefByNumericOrder(i);	// Get a pointer to the site
		//site     = site_ptr->GetSiteNum();						// Get numerical site number
	 	test_ptr = m_test_program.GetTestByRowAndSiteIdx(row_id, i);		// Get a pointer to the test

		// Make sure the test exists on this site (fast binning)
		if (test_ptr != NULL){

			// Save first valid site to check all sites for common scale
			if (!first_site_found){
				first_valid_test_ptr = test_ptr;
				first_site_found = true;
			}

			// Make sure there are valid runs
			if (test_ptr->GetRuns() != 0){
				// Set some defaults if this is the first valid site
				if (first_valid_test_ptr == test_ptr){
					min_mean = test_ptr->mean;
					max_mean = test_ptr->mean;
					hist_min = test_ptr->mean - std_mult*test_ptr->std;
					hist_max = test_ptr->mean + std_mult*test_ptr->std;
					// Check for hist_min = hist_max, i.e. if std was = 0.0
					if (hist_min == hist_max){
						//printf("RTS - Hist limits match-test# %lu\n", test_ptr->tnum);
						if (hist_min == 0.0){
							hist_min = -1.0;
							hist_max =  1.0;
						}
						else{
							if (test_ptr->llimFlag)
								hist_min = test_ptr->min  * low_limit_mult  [signOf(test_ptr->min)];
							else
								hist_min = test_ptr->llim * low_limit_mult  [signOf(test_ptr->llim)];
							if (test_ptr->hlimFlag)
								hist_max = test_ptr->max  * high_limit_mult [signOf(test_ptr->max)];
							else
								hist_max = test_ptr->hlim * high_limit_mult [signOf(test_ptr->hlim)];
						}
					}
				}

				/*
				 *  Correct any unit scale mismatch between sites.
				 *  i.e.  Site 1 is dlog'd in volts, Site 2 is in millivolts
				 */
				if (test_ptr->common_scale != first_valid_test_ptr->common_scale){

					new_scale = pow(10.0, first_valid_test_ptr->common_scale - test_ptr->common_scale);

					if (test_ptr->mean < min_mean){
						min_mean = test_ptr->mean * new_scale;
						hist_min = (test_ptr->mean - std_mult*test_ptr->std) * new_scale;
					}
					if (test_ptr->mean > max_mean){
						max_mean = test_ptr->mean * new_scale;
						hist_max = (test_ptr->mean + std_mult*test_ptr->std) * new_scale;
					}
				}
				else{
					if (test_ptr->mean < min_mean){
						min_mean = test_ptr->mean;
						hist_min = test_ptr->mean - std_mult*test_ptr->std;
					}
					if (test_ptr->mean > max_mean){
						max_mean = test_ptr->mean;
						hist_max = test_ptr->mean + std_mult*test_ptr->std;
					}
				}
			} // if runs != 0
		} // if test_ptr is not NULL
        // Plot histogram for only the current site
        if (!m_prefs.GetShowAllSites())
            break;
	} // site loop

	// Now create the histogram arrays per site
	for (i=0; i < num_sites; i++){
		//site_ptr = m_test_program.GetSiteRefByNumericOrder(i);	// Get a pointer to the site
		//site     = site_ptr->GetSiteNum();						// Get numerical site number
	 	test_ptr = m_test_program.GetTestByRowAndSiteIdx(row_id, i);		// Get a pointer to the test

		// Zero histogram array
		for (x=0; x<hist_bins; x++)
			hist_array[i][x] = 0.0;

		// Make sure the test exists on this site (fast binning)
		if (test_ptr != NULL){

			// Make sure test has valid runs
			if (test_ptr->GetRuns() != 0){

				/*
				 *  Correct any unit scale mismatch between sites.
				 *  i.e.  Site 1 is dlog'd in volts, Site 2 is in millivolts
				 */
				if (test_ptr->common_scale != first_valid_test_ptr->common_scale){

					new_scale = pow(10.0, first_valid_test_ptr->common_scale - test_ptr->common_scale);

					// Scale data array to match the first site
					float *tmp_data = new float [test_ptr->GetRuns()];
					for (run = 0; run < test_ptr->GetRuns(); run++)
						tmp_data[run] = test_ptr->resultAry[run] * new_scale;

					// Calculate histogram
					/*ret_val =*/ CalculateHistogram (hist_bins,
					                              hist_min,
					                              hist_max,
					                              tmp_data,
					                              1,
					                              hist_array[i],
					                              test_ptr->GetRuns());

					// Clean-up
					delete []tmp_data;
					tmp_data = NULL;
				}
				else
					// Calculate histogram
					/*ret_val =*/ CalculateHistogram (hist_bins,
					                              hist_min,
					                              hist_max,
					                              &test_ptr->resultAry[0],
					                              1,
					                              hist_array[i],
					                              test_ptr->GetRuns());
			} // if runs != 0
		} // if test_ptr != NULL
	}  // end site loop

	// Open histogram data file
	file_name = wxString::Format("%s/hist_zoom.dat", m_plot_dir.c_str());
	datafile  = fopen(file_name, "w+");
	if (datafile==NULL){
		printf("Couldn't write Histogram data file\n");
		return (false);
	}


//	----------------------------------
//	WRITE DATA TO FILE
//	----------------------------------

	// Curve-fit
        {
		// CDF (Cumulative Distribution Function)
		if (m_prefs.GetHistCDF()){
			for (site_idx=0; site_idx < num_sites; site_idx++){
				for (x=1; x < hist_bins; x++){
					hist_array[site_idx][x] += hist_array[site_idx][x-1];
				}
			}
		}

		// No curve fit
		x_step = (hist_max - hist_min)/(hist_bins-1);
		for (x=0; x<hist_bins; x++){
			x_val = hist_min + (x*x_step);
			if (x_val > 1.0 || x_val < -1.0)
				fprintf(datafile, "%.1f ", x_val);
			else
				fprintf(datafile, "%.3f ", x_val);
			for (site_idx = 0; site_idx < num_sites; site_idx++)
				fprintf(datafile, "%f ", hist_array[site_idx][x]);
			fprintf(datafile, "\n");
		}
	}
	fflush(datafile);
	fclose(datafile);

	// Free memory
	for (site_idx=0; site_idx < num_sites; site_idx++){
		if (hist_array[site_idx]){
			delete [] hist_array[site_idx];
			hist_array[site_idx] = NULL;
		}
	}
	if (hist_array){
		delete [] hist_array;
		hist_array = NULL;
	}
	return(true);
}


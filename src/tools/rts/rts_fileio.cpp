/////////////////////////////////////////////////////////////////////////////
// Name:        rts_fileio.cpp
// Purpose:     Class to save/load files
// Author:      Rick Mancuso
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_FILEIO_H
#include <rts_fileio.h>
#endif
#ifndef RTS_MAIN_H
#include <rts_main.h>
#endif
#ifndef RTS_PLOT_H
#include <rts_plot.h>
#endif
#ifndef RTS_PREFS_H
#include <rts_prefs.h>
#endif
#ifndef RTS_DLOGS_H
#endif
#include <math.h>
#include <wx/tokenzr.h>
#include <sstream>
#include <iomanip>

/**
  
 */ 
RTSFile::RTSFile (MainFrame *frame, xTestProgram *test_program, RTSPlot *plotter, RTSPrefs *prefs)
 :
 m_frame(frame), m_test_program(test_program), m_plotter(plotter),
 m_prefs(prefs), m_owner ( (wxEvtHandler*)frame )
{
}

RTSFile::RTSFile (xTestProgram *test_program, RTSPrefs *prefs)
 : m_test_program(test_program)
 , m_frame(nullptr)
 , m_prefs(prefs)
{
}

RTSFile::RTSFile (MainFrame *frame, RTSCorrelateDlog *correlate)
: m_frame(frame)
{
}

RTSFile::~RTSFile ()
{
}


// Error handler for HPDF
void pdfErrorHandler  (HPDF_STATUS error_no, HPDF_STATUS detail_no, void *user_data)
{
    printf ("PDF ERROR: error_no=%04X, detail_no=%u\n", (HPDF_UINT)error_no,
                (HPDF_UINT)detail_no);
    throw std::exception (); // throw exception on error
}


wxString RTSFile::wxFindFile ( wxString path,  wxString sub_dir, wxString filename )
{
   if ((path.IsEmpty()) || (filename.IsEmpty())) return wxEmptyString;

   wxStringTokenizer tokenizer(path, ":");
   while (tokenizer.HasMoreTokens())
   {
      wxString token = tokenizer.GetNextToken();
      wxString check_path = token;
      if(!sub_dir.IsEmpty())
      {
        check_path += "/";
        check_path += sub_dir;
      }
      check_path += "/";
      check_path += filename;

      if(wxFileExists(check_path))
      {
        return check_path;
      }
   }
    return wxEmptyString;
}


/*
 * This function will sort one particular stat (Cp, Cpk, etc.) in ascending order
 * It will ignore duplicate entries of the same test number from different sites
 *
 * int size:  Determines how many items will exist in the final list
 */

void RTSFile::sortTestsByValue (int stat_type, int size, SortedStats *stats)
{
	int 			idx, used;
	int				i, site, num_sites, all_sites_idx, site_idx;
	unsigned int 	test_idx, num_tests, *used_tests=NULL;
	float 			stored_data;
	bool 			use_this_test, use_test_range, first_site_found=false;
	xSite 		   *site_ptr=NULL;
	xTest		   *test_ptr=NULL;

	// Initialize the sort array
	for (i=0; i < size; i++){
		stats[i].value    = INFINITY;
		stats[i].test_ptr = NULL;
	}

	// Get number of sites (subtract because of All Sites)
	num_sites = m_test_program->GetNumSites() - 1;

	// Set All Sites index
	all_sites_idx = num_sites;

	// See if the user wants to limit the test number range
	if (m_prefs)
		use_test_range = m_prefs->GetPdfTestRangeRB();
	else
		use_test_range = false;
	

	// Get the number of tests
	if (use_test_range)
		num_tests = m_test_program->GetNumFilteredTests();
	else
		num_tests = m_test_program->GetNumTests();

	for (idx=0; idx < size; idx++){

		// Loop through every test to sort
		for (test_idx=0; test_idx < num_tests; test_idx++){

			// Loop through sites to find the lowest value
			for (site_idx=0; site_idx < num_sites; site_idx++){
				site_ptr = m_test_program->GetSiteRefByNumericOrder(site_idx);	// Get a pointer to the site
				site     = site_ptr->GetSiteNum();								// Get numerical site number
				test_ptr = m_test_program->GetTestByRowAndSiteIdx(test_idx, site_idx);	// Get a pointer to the test

				// Make sure the test exists on this site
				if (test_ptr != NULL){
					// Include this test
					switch (stat_type)
					{
						case COL_STD:
							stored_data = test_ptr->std;
							break;
						case COL_RANGE:
							stored_data = test_ptr->range;
							break;
						case COL_CP:
							stored_data = test_ptr->cp;
							break;
						case COL_CPK:
							stored_data = test_ptr->cpk;
							break;
						default:
							stored_data = test_ptr->cpk;
					}

					if ((!isinf(stored_data)) && (!isnan(stored_data))){
						if (stored_data <  stats[idx].value){
							use_this_test = true;
							for (used=0; used < idx; used++){
								if (stats[used].test_ptr->tnum == test_ptr->tnum){
									use_this_test = false;
									break;
								}
							}
							if (use_this_test){
								stats[idx].value    = stored_data;
								stats[idx].test_ptr = test_ptr;
								stats[idx].site     = site;
								stats[idx].fails    = m_test_program->GetTestByRowAndSiteIdx(test_idx, all_sites_idx)->failCount;
//								stats[idx].fails    = m_test_program->GetTestByRowAndSiteIdx(test_idx, m_frame->GetAllSiteIndex())->failCount;
							}
						}
					} //if stored_data is valid
				} // test_ptr != NULL
			} // site loop
		} // test loop
	} // sort loop
}


/*
 * This procedure writes the statistics data to a file in csv format
 * It includes SW & HW binning, device ID, and wafer X/Y coordinates per run
 */
bool RTSFile::WriteStatsCSV (const std::string &filename, bool cpkToLimits, double targetCpk)
{
    xTest          *test_ptr=NULL;
    xSite          *site_ptr;
    unsigned int    i, site_idx;
    unsigned int    site, all_sites_idx, num_sites;
    unsigned int   /*num_tests,*/ test, run, max_runs;
    size_t          len, max_len;
    string          operator_name;
    string          site_list;
    string          stats_header;
    string          tname_padding;
    float           value;
    std::stringstream ss;

    // 0pen the file for writing
    std::ofstream output(filename, std::ios::out);

    // Check if the file open failed
    if (!output.is_open())
        return (false);

    // Get max runs
    max_runs = m_test_program->GetNumRunsMax();

    // Get number of sites
    num_sites = m_test_program->GetNumSites(); // includes ALL_SITES data at the end

//  all_sites_idx = m_frame->GetAllSiteIndex();
    all_sites_idx = num_sites - 1;

    for(i=0; i < num_sites - 2; i++)
    {
        site_ptr = m_test_program->GetSiteRefByNumericOrder(i);  // Get a pointer to the site
        if (site_ptr != NULL)                                    // This site has data in it, otherwise skip it
        {
            site       = site_ptr->GetSiteNum();                 // Get numerical site number
            ostringstream oss;
            oss << site << ",";
            site_list += oss.str();
        }
    }
    site_ptr = m_test_program->GetSiteRefByNumericOrder(i);     // Get a pointer to the last site
    if (site_ptr != NULL)                                       // This site has data in it, otherwise skip it
    {
        site       = site_ptr->GetSiteNum();                    // Get numerical site number
        ostringstream oss;
        oss << site;
        site_list += oss.str();
    }

    // Operator name
    if (m_test_program->GetRanRealtime())
        operator_name = m_frame->GetUserId();                   // Get linux username
    else
        operator_name = m_test_program->operator_name.c_str();  // Get name from stdf file

    // Get pointer to the name in the filepath
    size_t str_ptr = filename.find_last_of('/');
//    if (str_ptr == string::npos)
//        return (false);

    // Find the longest test name string
    max_len = 0;
    site_ptr = m_test_program->GetSiteRefByNumericOrder(all_sites_idx);  // use all_sites_idx
    if (site_ptr != NULL)
    {
        for(test=0; test < m_test_program->GetNumGlobalTests(); test++)
        {
            // Get a pointer to the test
            test_ptr = m_test_program->GetTestByRowAndSiteIdx(test, all_sites_idx);

            if ((test_ptr != NULL)){
                len = test_ptr->tname.size();
                if (len > max_len)
                    max_len = len;
            }
        }
    }

    // Print header info
    ss << "// comment\n";
    ss << "--\n";
    ss << "RTS_rev            ," << std::setprecision(2) << std::fixed << RTS_REV << "\n";
    ss << "Filename           ," << filename.substr(str_ptr+1) << "\n";
    ss << "Setup_Time         ," << m_test_program->setup_time << "\n";
    ss << "Start_Time         ," << m_test_program->start_time << "\n";
    ss << "Dutboard           ,  \n";
    ss << "Program_Name       ," << m_test_program->prog_name << "\n";
    ss << "Part_Type          ," << m_test_program->part_type << "\n";
    ss << "Site_Count         ," << num_sites - 1 << "\n";
    ss << "Site_List          ," << site_list << "\n";
    ss << "Device_List        ,  \n";
    ss << "Number_of_Tests    ," << m_test_program->GetNumGlobalTests() << "\n";
    ss << "Number_of_Runs     ," << m_test_program->GetNumRunsMax() << "\n";
    ss << "Tester_Name        ," << (m_frame ? m_frame->GetTesterName() : "") << "\n";
    ss << "Workstation_Name   ," << m_test_program->workstation_name << "\n";
    ss << "Operator_Name      ," << operator_name << "\n";
    ss << "Tester_Type        ," << m_test_program->tester_type << "\n";
    ss << "OS_Type            ," << m_test_program->os_type << "\n";
    ss << "OS_Version         ," << m_test_program->os_ver << "\n";
    ss << "Lot_ID             ," << m_test_program->lot_id << "\n";
    ss << "Sublot_ID          ," << m_test_program->sublot_id << "\n";
    ss << "Temperature        ," << m_test_program->test_temp << "\n";
    ss << "Note1              ,  \n";
    ss << "Note2              ,  \n";
    if (cpkToLimits)
        ss << "Target_CPK         ," << targetCpk << "\n";

    if (m_test_program->GetWaferID() != "")
    {
        ss << "\nWAFER INFORMATION\n";
        ss << "Wafer_ID           ," << m_test_program->GetWaferID() << "\n";
        ss << "Diameter           ," << m_test_program->GetWaferDiameter() << "\n";
        ss << "Die_Height         ," << m_test_program->GetWaferDieHeight() << "\n";
        ss << "Die_Width          ," << m_test_program->GetWaferDieWidth() << "\n";
        ss << "Units              ," << m_test_program->GetWaferUnits() << "\n";
        ss << "Flat_Orientation   ," << m_test_program->GetWaferFlatOrientation() << "\n";
        ss << "Center_X           ," << m_test_program->GetWaferCenterX() << "\n";
        ss << "Center_Y           ," << m_test_program->GetWaferCenterY() << "\n";
        ss << "Positive_X_dir     ," << m_test_program->GetWaferPosXDir() << "\n";
        ss << "Positive_Y_dir     ," << m_test_program->GetWaferPosYDir() << "\n";
    }
    ss << "---\n\n";

    if (cpkToLimits)
        stats_header = "   INDEX,    SITE,      TNUM,    RUNS,    FAILS,         LLIM,     LLIM(w/Cpk),   HLIM(w/Cpk),        HLIM,           MIN,          MEAN,           MAX,         RANGE,           STD,           CP,            CPK,      UNITS,    TNAME";
    else
        stats_header = "   INDEX,    SITE,      TNUM,    RUNS,    FAILS,         LLIM,          HLIM,           MIN,          MEAN,           MAX,         RANGE,           STD,           CP,            CPK,      UNITS,    TNAME";
    stats_header.append(max_len-4, ' ');  // Pad spacing to max test name string

    // Write the data to file
    // SITE LOOP
    for(site_idx=0; site_idx < num_sites; ++site_idx)
    {
        // Get a pointer to the site
        site_ptr = m_test_program->GetSiteRefByNumericOrder(site_idx);
        if (site_ptr != NULL)  // This site has data in it, otherwise skip it
        {
            // Get numerical site number
            site      = site_ptr->GetSiteNum();
            //num_tests = site_ptr->GetNumTests();

            // --------------------------------
            // PRINT PER-RUN HEADER INFORMATION
            // --------------------------------
            if (site_idx != all_sites_idx)
            {
                string temp;
                temp.append("        ,        ,          ,        ,         ,             ,              ,              ,              ,              ,              ,              ,             ,               ,           ,         ");
                //~ temp.append(max_len+6, ' ');
                temp.append(max_len, ' ');
                ss << temp;

                // RUN NUM
                ss << "      ,Run Num";
                for(run = 1; run <= max_runs; ++run)
                {
                    ss << "," << std::setw(15) << run;
                }
                ss << "\n";

                // PART ID
                ss << temp;
                ss << "      ,Part ID";
                for(run = 1; run <= max_runs; ++run)
                {
                    if (site_ptr->GetSiteValidRun(run))
                        ss << "," << std::setw(15) << std::setprecision(4) << site_ptr->GetPartID(run);
                    else
                        ss << ",               ";
                }
                ss << "\n";

                // SW BIN
                ss << temp;
                ss << "       ,SW Bin";
                for(run = 1; run <= max_runs; ++run)
                {
                    if (site_ptr->GetSiteValidRun(run))
                        ss << "," << std::setw(15) << site_ptr->GetSWBin(run);
                    else
                        ss << ",               ";
                }
                ss << "\n";

                // HW BIN
                ss << temp;
                ss << "       ,HW Bin";
                for(run = 1; run <= max_runs; ++run)
                {
                    if (site_ptr->GetSiteValidRun(run))
                        ss << "," << std::setw(15) << site_ptr->GetHWBin(run);
                    else
                        ss << ",               ";
                }
                ss << "\n";

                // WAFER X-coordinate
                ss << temp;
                ss << "      ,Wafer X";
                for(run = 1; run <= max_runs; ++run)
                {
                    if (site_ptr->GetSiteValidRun(run) && site_ptr->GetWaferX(run) != PRR_INVALID_WAFER)
                        ss << "," << std::setw(15) << site_ptr->GetWaferX(run);
                    else
                        ss << ",               ";
                }
                ss << "\n";

                // WAFER Y-coordinate
                ss << temp;
                ss << "      ,Wafer Y";
                for(run = 1; run <= max_runs; ++run)
                {
                    if (site_ptr->GetSiteValidRun(run) && site_ptr->GetWaferY(run) != PRR_INVALID_WAFER)
                        ss << "," << std::setw(15) << site_ptr->GetWaferY(run);
                    else
                        ss << ",               ";
                }
                ss << "\n";

                // TEST TIME
                ss << temp;
                ss << ",Test Time (s)";
                for(run = 1; run <= max_runs; ++run)
                {
                    if (site_ptr->GetSiteValidRun(run))
                        ss << "," << std::setw(15) << std::fixed << std::setprecision(3) << site_ptr->GetTestTime(run)/1000.;
                    else
                        ss << ",               ";
                }
                ss << "\n";
            }

            // Print stats header row
            ss << stats_header;
            ss << "\n";

            for(test=0; test < m_test_program->GetNumGlobalTests(); ++test)
            {
                // Get a pointer to the test
                test_ptr = m_test_program->GetTestByRowAndSiteIdx(test, site_idx);

                if ((test_ptr != NULL)){
                    if (site_idx == all_sites_idx)
                    {
                        // Print "ALL site" statistics
                        ss << std::setw(7)  << test+1                   << ",";
                        ss << std::setw(9)  << "ALL"                    << ",";
                        ss << std::setw(10) << test_ptr->tnum           << ",";
                        ss << std::setw(8)  << test_ptr->GetValidRuns() << ",";
                        ss << std::setw(8)  << test_ptr->failCount      << ",";
                        if (m_prefs)
                            ss << std::setprecision(m_prefs->GetPrecision()) << std::fixed;
                        else
                            ss << std::setprecision(3) << std::fixed;
                        ss << std::setw(14) << test_ptr->llim           << ",";
                        if (cpkToLimits)
                        {
                            ss << std::setw(14) << test_ptr->mean - 3*targetCpk*test_ptr->std << ",";
                            ss << std::setw(14) << test_ptr->mean + 3*targetCpk*test_ptr->std << ",";
                        }
                        ss << std::setw(14) << test_ptr->hlim           << ",";
                        ss << std::setw(14) << test_ptr->min            << ",";
                        ss << std::setw(14) << test_ptr->mean           << ",";
                        ss << std::setw(14) << test_ptr->max            << ",";
                        ss << std::setw(14) << test_ptr->range          << ",";
                        ss << std::setw(14) << test_ptr->std            << ",";
                        ss << std::setw(14) << test_ptr->cp             << ",";
                        ss << std::setw(14) << test_ptr->cpk            << ",";
                        ss << std::setw(9)  << test_ptr->units          << ",      ";
                        ss << std::setw(max_len+3) << std::left << test_ptr->tname;
                        ss << std::right;
                    }
                    else
                    {
                        // Print statistics
                        ss << std::setw(7)  << test+1                   << ",";
                        ss << std::setw(8)  << site                     << ",";
                        ss << std::setw(11) << test_ptr->tnum           << ",";
                        ss << std::setw(8)  << test_ptr->GetValidRuns() << ",";
                        ss << std::setw(8)  << test_ptr->failCount      << ",";
                        if (m_prefs)
                            ss << std::setprecision(m_prefs->GetPrecision()) << std::fixed;
                        else
                            ss << std::setprecision(3) << std::fixed;
                        ss << std::setw(14) << test_ptr->llim           << ",";
                        if (cpkToLimits)
                        {
                            ss << std::setw(14) << test_ptr->mean - 3*targetCpk*test_ptr->std << ",";
                            ss << std::setw(14) << test_ptr->mean + 3*targetCpk*test_ptr->std << ",";
                        }
                        ss << std::setw(14) << test_ptr->hlim           << ",";
                        ss << std::setw(14) << test_ptr->min            << ",";
                        ss << std::setw(14) << test_ptr->mean           << ",";
                        ss << std::setw(14) << test_ptr->max            << ",";
                        ss << std::setw(14) << test_ptr->range          << ",";
                        ss << std::setw(14) << test_ptr->std            << ",";
                        ss << std::setw(14) << test_ptr->cp             << ",";
                        ss << std::setw(14) << test_ptr->cpk            << ",";
                        ss << std::setw(9)  << test_ptr->units          << ",      ";
                        ss << std::setw(max_len+3) << std::left << test_ptr->tname    << ",,";
                        ss << std::right;

                        // Print run data skipping missing runs
                        ss << "               ";
                        int precision = 4;
                        if (m_prefs && m_prefs->GetPrecision() > 4)
                            precision = m_prefs->GetPrecision();

                        if (test_ptr->GetResultByRun(1, value))
                            ss << std::setw(15) << std::setprecision(precision) << value;
                        else
                            ss << "               ";

                        for(run = 2; run <= max_runs; ++run){
                            if (test_ptr->GetResultByRun(run, value))
                                ss << "," << std::setw(15) << std::setprecision(precision) << value;
                            else
                                ss << ",               ";
                        }
                    }
                    ss << "\n";
                }
            } // Test loop
            ss << "\n\n";
        } // Site loop
    }

    output << ss.rdbuf();
    output.close();

    return(true);
}


/*
 * Save the statistics data and plots as a PDF presentation
 * (This function uses the Haru PDF library)
 */
bool RTSFile::WriteStatsPDF (const wxString &filename)
{
    SortedStats         stats[SUMMARY_SIZE];
    HPDF_Doc            pdf;
    HPDF_Date           cur_date;
    size_t              pos;
    time_t              rawtime;
    tm                         t;
    struct tm          *timeinfo = &t;
    wxString            buf;
    HPDF_REAL           tnum_w, tname_w, text_w;
    HPDF_Font           times_b_font, helv_font, cour_font/*, cour_b_font*/;
    HPDF_Outline        root, outline;
    HPDF_Page           page, cpkPage, *stats_page;
    HPDF_REAL           height, width;
    HPDF_Destination    dst;
    HPDF_Annotation     annot;
    HPDF_Image          image;
    HPDF_Rect           rect;
    HPDF_Point          tp;
    wxString            logo_path, swoosh_path, test_name, tnum_title, outline_name;
    wxString            site_stats, cpk_stats1, cpk_stats2, cpk_stats3, low_lim, hi_lim;
    wxString            file_trend, file_hist;
    int                 i, optional_header_count, line_count, num_sites, site, site_idx, progress_fraction;
    signed int                test_idx, num_tests, page_count;
    bool                use_test_range, first_site_found;
    float               x,y,dy;
    xSite              *site_ptr=NULL;
    xTest              *test_ptr=NULL;
    wxString            header1 = wxT(" SITE    RUNS     FAILS         MIN          MEAN           MAX          RANGE          STD          CP           CPK     UNITS");
    wxString            header2 = wxT(" ____    ____     _____         ___          ____           ___          _____          ___          __           ___     _____");
    wxString            header3 = wxT("   TNUM        SITE              RANGE                     STD                        CP                        CPK          FAILS       UNITS                     TNAME");
    bool                temp_plot_all_sites;

    // Store user's plot_all_sites setting and set it to true for the PDF
    temp_plot_all_sites = m_prefs->GetShowAllSites();
    m_prefs->SetShowAllSites(true);

    if (m_frame->GetPdfDebug()) system("clear");        //clears the screen

    wxCommandEvent update_progress (wxEVT_UPDATE_PROGRESS_BAR);

    pdf = HPDF_New (pdfErrorHandler, NULL);
    if (!pdf) {
        printf ("error: cannot create PdfDoc object\n");
        return (false);
    }

    try {
        if (m_frame->GetPdfDebug()) printf("---Starting PDF creation---\n");
        // do page description processes (do not have to check function return codes)
        HPDF_SaveToFile (pdf, filename.c_str());

        // Get number of sites (subtract because of All Sites)
        num_sites = m_test_program->GetNumSites() - 1;

        // Get local timestamp (gives PDF the right time in Windows, not in Linux)
        time ( &rawtime );
        timeinfo = localtime_r ( &rawtime, timeinfo );

        cur_date.day     = timeinfo->tm_mday;
        cur_date.year    = timeinfo->tm_year+1900;
        cur_date.month   = timeinfo->tm_mon+1;
        cur_date.hour    = timeinfo->tm_hour;
        cur_date.minutes = timeinfo->tm_min;
        cur_date.seconds = timeinfo->tm_sec;
        cur_date.ind = ' ';
        cur_date.off_hour = 0;
        cur_date.off_minutes = 0;

        // Set some file attributes
        HPDF_SetInfoAttr        (pdf, HPDF_INFO_AUTHOR, wxGetUserId()); //m_frame->GetUserId());
        buf = wxString::Format("%s statistics", m_test_program->prog_name.c_str());
        HPDF_SetInfoAttr        (pdf, HPDF_INFO_TITLE,  buf.c_str());
        HPDF_SetInfoDateAttr    (pdf, HPDF_INFO_CREATION_DATE, cur_date);
        HPDF_SetInfoAttr        (pdf, HPDF_INFO_CREATOR,  "LTXC Real-time Statistics");
        HPDF_SetCompressionMode (pdf, HPDF_COMP_ALL);

        /*
         * Build PDF using Haru
         */

        // Load fonts
        times_b_font = HPDF_GetFont (pdf, "Times-Bold",   NULL);
        helv_font    = HPDF_GetFont (pdf, "Helvetica",    NULL);
        cour_font    = HPDF_GetFont (pdf, "Courier",      NULL);
        //cour_b_font  = HPDF_GetFont (pdf, "Courier-Bold", NULL);

        // Set page mode to use outlines
        HPDF_SetPageMode  (pdf, HPDF_PAGE_MODE_USE_OUTLINE);

        root = HPDF_CreateOutline (pdf, NULL, "Test list", NULL);
        HPDF_Outline_SetOpened    (root, HPDF_TRUE);

        /*
         * Create cover page
         */
        page   = HPDF_AddPage (pdf);
        HPDF_Page_SetSize (page, HPDF_PAGE_SIZE_LETTER, HPDF_PAGE_LANDSCAPE);
        height = HPDF_Page_GetHeight (page);
        width  = HPDF_Page_GetWidth  (page);
        if (m_frame->GetPdfDebug()) printf("Created cover page\n");

        // Set outline name and have it point to the top of the page
        outline = HPDF_CreateOutline (pdf, root, "Cover page", NULL);
        dst     = HPDF_Page_CreateDestination (page);
        HPDF_Destination_SetFit      (dst);
        HPDF_Outline_SetDestination  (outline, dst);
        if (m_frame->GetPdfDebug()) printf("Created outline\n");

        // Cover page swoosh
        swoosh_path = wxFindFile(getenv("BITMAP_PATH"), "rts_icons", "swoosh.jpg" );
        image       = HPDF_LoadJpegImageFromFile (pdf, swoosh_path.c_str());
        HPDF_Page_DrawImage (page, image, 16, 75, HPDF_Image_GetWidth (image)*0.95, HPDF_Image_GetHeight (image)*0.95);
        if (m_frame->GetPdfDebug()) printf("Draw swoosh\n");

        // Cover page company logo
        logo_path = wxFindFile(getenv("BITMAP_PATH"), "rts_icons", "company_logo.png");
        image = HPDF_LoadPngImageFromFile (pdf, logo_path.c_str());
        HPDF_Page_DrawImage (page, image, 685, 10, HPDF_Image_GetWidth (image), HPDF_Image_GetHeight (image));
        if (m_frame->GetPdfDebug()) printf("Draw company logo\n");

        // Cover page tester/program information
        if (m_frame->GetPdfDebug()) printf("Calculating cover page text\n");
        wxString os_buf     = wxString::Format("OS:  %s / %s", m_test_program->os_ver.c_str(), m_test_program->os_type.c_str());
        wxString tester_buf = wxString::Format("Tester:  %s / %s", m_test_program->tester_type.c_str(), m_test_program->workstation_name.c_str());
        wxString site_buf   = wxString::Format("Sites:  %d", num_sites);
        wxString runs_buf   = wxString::Format("Runs:  %u", m_test_program->GetNumRunsMax());
        wxString lot_buf    = wxString::Format("Lot:  %s", m_test_program->lot_id.c_str());
        wxString sublot_buf = wxString::Format("Sublot:  %s", m_test_program->sublot_id.c_str());
        if (m_frame->GetPdfDebug()) printf("OS:  %s / %s\n", m_test_program->os_ver.c_str(), m_test_program->os_type.c_str());
        if (m_frame->GetPdfDebug()) printf("Tester:  %s / %s\n", m_test_program->tester_type.c_str(), m_test_program->workstation_name.c_str());
        if (m_frame->GetPdfDebug()) printf("Sites:  %d\n", num_sites);
        if (m_frame->GetPdfDebug()) printf("Runs:  %u\n", m_test_program->GetNumRunsMax());
        if (m_frame->GetPdfDebug()) printf("Lot:  %s\n", m_test_program->lot_id.c_str());
        if (m_frame->GetPdfDebug()) printf("Sublot:  %s\n", m_test_program->sublot_id.c_str());

        // Cover page text
        optional_header_count = 0;
        HPDF_Page_BeginText         (page);
        HPDF_Page_SetFontAndSize    (page, helv_font,  28);
        HPDF_Page_SetRGBFill        (page, 1.0, 1.0, 1.0);
        HPDF_Page_TextOut           (page, (width / 2)+160, (height/2+120),    "Statistics Report");
        HPDF_Page_SetFontAndSize    (page, times_b_font,  22);
        HPDF_Page_SetRGBFill        (page, 0, 129./255., 198./255.);
        text_w = HPDF_Page_TextWidth(page, m_test_program->prog_name.c_str());
        HPDF_Page_TextOut           (page, ((width-text_w)/ 2)-5, (height/2)-30, m_test_program->prog_name.c_str());
        HPDF_Page_SetFontAndSize    (page, times_b_font,  16);
        text_w = HPDF_Page_TextWidth(page, m_test_program->start_time.c_str());
        HPDF_Page_SetRGBFill        (page, 0, 0, 0);
        if (m_frame->GetPdfDebug()) printf("Added cover page text\n");

        if (m_test_program->part_type != wxEmptyString){
            optional_header_count++;
            HPDF_Page_TextOut       (page, ((width - text_w)/ 2), (height/2)-60, m_test_program->part_type.c_str());
            HPDF_Page_MoveTextPos   (page, 0, -22);
            HPDF_Page_ShowText      (page, m_test_program->start_time.c_str());
        }
        else
            HPDF_Page_TextOut       (page, ((width - text_w) / 2), (height/2)-60, m_test_program->start_time.c_str());

        HPDF_Page_MoveTextPos       (page, 0, -22);
        HPDF_Page_ShowText          (page, os_buf.c_str());
        HPDF_Page_MoveTextPos       (page, 0, -22);
        HPDF_Page_ShowText          (page, tester_buf.c_str());
        if (m_test_program->lot_id != wxEmptyString){
            optional_header_count++;
            HPDF_Page_MoveTextPos   (page, 0, -22);
            HPDF_Page_ShowText      (page, lot_buf.c_str());
        }
        if (m_test_program->sublot_id != wxEmptyString){
            optional_header_count++;
            HPDF_Page_MoveTextPos   (page, 0, -22);
            HPDF_Page_ShowText      (page, sublot_buf.c_str());
        }
        HPDF_Page_MoveTextPos       (page, 0, -22);
        HPDF_Page_ShowText          (page, site_buf.c_str());
        HPDF_Page_MoveTextPos       (page, 0, -22);
        HPDF_Page_ShowText          (page, runs_buf.c_str());
        HPDF_Page_EndText           (page);

        // Draw vertical line
        HPDF_Page_SetRGBStroke  (page, 1., 182./255., 3./255.);     //LTXC yellow
        HPDF_Page_SetLineWidth  (page, 2);
        x  = 290;
        y  = 262;
        dy = 110 + (optional_header_count*22);
        HPDF_Page_MoveTo        (page, x, y);
        HPDF_Page_LineTo        (page, x, y-dy);
        HPDF_Page_Stroke        (page);

        /*
         * Create Cpk summary
         */
        cpkPage   = HPDF_AddPage (pdf);
        HPDF_Page_SetSize (cpkPage, HPDF_PAGE_SIZE_LETTER, HPDF_PAGE_LANDSCAPE);
        if (m_frame->GetPdfDebug()) printf("Add Cpk page\n");

        // Set outline name and have it point to the top of the page
        outline = HPDF_CreateOutline (pdf, root, "Cpk summary", NULL);
        dst     = HPDF_Page_CreateDestination (cpkPage);
        HPDF_Destination_SetFit     (dst);
        HPDF_Outline_SetDestination (outline, dst);

        // Sort the (SUMMARY_SIZE) lowest Cpk tests for this page
        sortTestsByValue (COL_CPK, SUMMARY_SIZE, stats);
        if (m_frame->GetPdfDebug()) printf("Sorted tests by Cpk\n");

        // See if the user wants to limit the test number range
        if (m_prefs)
            use_test_range = m_prefs->GetPdfTestRangeRB();
        else
            use_test_range = false;
        if (m_frame->GetPdfDebug()) printf("Use test range?: %d\n", use_test_range);

        // Get the number of tests to print
        if (use_test_range)
            num_tests = m_test_program->GetNumFilteredTests();
        else{
            m_test_program->UnsetTestFilter();              // Unset the filter in case it's being used in the list ctrl
            num_tests = m_test_program->GetNumTests();
        }
        if (m_frame->GetPdfDebug()) printf("Number of tests to pring: %d\n", num_tests);

        // Allocate one page per test
        stats_page = new HPDF_Page [num_tests];

        page_count = 0;

        // Loop through every test to build PDF
        for (test_idx=0; test_idx < num_tests; test_idx++){

            first_site_found = false;

            // Get first valid site for this test
            for (site_idx=0; site_idx < num_sites; site_idx++){
                site_ptr = m_test_program->GetSiteRefByNumericOrder(site_idx);  // Get a pointer to the site
                site     = site_ptr->GetSiteNum();                              // Get numerical site number
                test_ptr = m_test_program->GetTestByRowAndSiteIdx(test_idx, site_idx);  // Get a pointer to the test

                // Make sure the test exists on this site
                if (test_ptr != NULL){

                    // Save first valid site to check all sites for common scale
                    if (!first_site_found){
                        first_site_found = true;
                        break;
                    }
                }
            }

            // Exit if no valid sites are found
            if (!first_site_found){
                fprintf(stderr, "No valid site found for test!\n");
                delete [] stats_page;       // Clear page memory
                HPDF_Free (pdf);            // Clear PDF memory
                if (m_frame->GetPdfDebug()) printf("Exiting - No valid site found for test\n");
                return (false);
            }

            // Include this test:  Write the page to memory
            stats_page[page_count] = HPDF_AddPage (pdf);

            HPDF_Page_SetSize (stats_page[page_count], HPDF_PAGE_SIZE_LETTER, HPDF_PAGE_LANDSCAPE);
            height = HPDF_Page_GetHeight (stats_page[page_count]);
            width  = HPDF_Page_GetWidth  (stats_page[page_count]);

            // Generate PNG plots in a subdirectory
            file_trend = wxString::Format("%s/trend.png", m_frame->GetPdfDirectory().c_str());
            file_hist  = wxString::Format("%s/hist.png",  m_frame->GetPdfDirectory().c_str());

            m_plotter->CreateTrendData (test_idx);
            m_plotter->CreateHistogramData (test_idx);
            if (m_prefs){
                m_plotter->CreateTrendPict (test_idx, file_trend, RTS_PLOT_PDF,
                                    m_prefs->GetPdfTrendZoomCB(), m_prefs->GetShowGrid(),
                                    m_prefs->GetPdfTrendMeanCB(), true, true);
                m_plotter->CreateHistogramPict (test_idx, file_hist, RTS_PLOT_PDF,
                                    m_prefs->GetPdfHistZoomCB(), m_prefs->GetShowGrid(),
                                    m_prefs->GetHistShowMean(), true, true);
            }
            else{
                m_plotter->CreateTrendPict (test_idx, file_trend, RTS_PLOT_PDF,
                                    true, true, false, true, true);
                m_plotter->CreateHistogramPict (test_idx, file_hist, RTS_PLOT_PDF,
                                    true, true, false, true, true);
            }

            // Update progress bar
            if (m_frame){
                progress_fraction = ((page_count+1) * 100) / (num_tests);
                update_progress.SetInt(progress_fraction);
                update_progress.SetString("Formatting pages");
                m_owner->AddPendingEvent(update_progress);  // send event to main thread
            }

            // Remove pin from testname if the user requested it
            if (m_prefs){
                if (!m_prefs->GetPdfAppendPinCB()){
                    pos       = test_ptr->tname.find('/');
                    test_name = test_ptr->tname.substr(0,pos);
                }
                else
                    test_name = test_ptr->tname;
            }
            else
                test_name = test_ptr->tname;

            // Format tnum
            tnum_title = wxString::Format("Test: %u", test_ptr->tnum);

            // Format outline name
            outline_name = wxString::Format("%u:  %s", test_ptr->tnum, test_name.c_str());

            // Set outline name and have it point to the top of the stats_page[page_count]
            HPDF_Outline        outline = HPDF_CreateOutline (pdf, root, outline_name, NULL);
            HPDF_Destination    dst     = HPDF_Page_CreateDestination (stats_page[page_count]);
            HPDF_Destination_SetFit         (dst);
            HPDF_Outline_SetDestination     (outline, dst);

            HPDF_Page_BeginText             (stats_page[page_count]);

            // Test number centered at the top
            HPDF_Page_SetFontAndSize        (stats_page[page_count], helv_font,  14);
            tnum_w  = HPDF_Page_TextWidth   (stats_page[page_count], tnum_title);
            HPDF_Page_TextOut               (stats_page[page_count], (width - tnum_w)  / 2, height - 40, tnum_title);

            // Test name centered
            HPDF_Page_SetFontAndSize        (stats_page[page_count], helv_font,  16);
            tname_w = HPDF_Page_TextWidth   (stats_page[page_count], test_name);
            HPDF_Page_TextOut               (stats_page[page_count], (width - tname_w) / 2, height -60, test_name);

            // Print limits in top right corner
            low_lim = wxString::Format("LLIM: %14.3f", test_ptr->llim);
            hi_lim  = wxString::Format("HLIM: %14.3f", test_ptr->hlim);

            HPDF_Page_SetFontAndSize(stats_page[page_count], cour_font, 9);
            HPDF_Page_TextOut       (stats_page[page_count], 660, height - 35, low_lim);
            HPDF_Page_TextOut       (stats_page[page_count], 660, height - 47, hi_lim);

            // Print stats header
            HPDF_Page_SetFontAndSize(stats_page[page_count], cour_font, 10);
            HPDF_Page_TextOut       (stats_page[page_count], 10, height - 100, header1);
            HPDF_Page_TextOut       (stats_page[page_count], 10, height - 103, header2);

            line_count = 0;

            HPDF_Page_MoveTextPos   (stats_page[page_count], 0, -15);

            // Print stats for All Sites
            test_ptr = m_test_program->GetTestByRowAndSiteIdx(test_idx, num_sites);
            if (test_ptr != NULL)
            {
                // Create All sites statistics row
                std::stringstream ss;
                ss << " All  ";
                ss << std::setw(7)  << test_ptr->GetRuns();
                ss << std::setw(9)  << test_ptr->failCount;
                ss << std::setprecision(m_prefs->GetPrecision()) << std::fixed;
                ss << std::setw(14) << test_ptr->min;
                ss << std::setw(14) << test_ptr->mean;
                ss << std::setw(14) << test_ptr->max;
                ss << std::setw(14) << test_ptr->range;
                ss << std::setw(14) << test_ptr->std;
                ss << std::setw(13) << test_ptr->cp;
                ss << std::setw(13) << test_ptr->cpk;
                ss << std::setw(8)  << test_ptr->units;
                std::string siteStats = ss.str();

                HPDF_Page_ShowText      (stats_page[page_count], siteStats.c_str());
                HPDF_Page_MoveTextPos   (stats_page[page_count], 0, -13);

                // See if this test needs a hyperlink from the summary page
                for (i=0; i < SUMMARY_SIZE; i++){
                    if (stats[i].test_ptr != NULL){
                        if (stats[i].test_ptr->tnum == test_ptr->tnum)
                            stats[i].page = &stats_page[page_count];
                    }
                }
            }

            // Print stats per site
            for (site_idx=0; site_idx < num_sites; site_idx++){
                site_ptr = m_test_program->GetSiteRefByNumericOrder(site_idx);  // Get a pointer to the site
                site     = site_ptr->GetSiteNum();                              // Get numerical site number
                test_ptr = m_test_program->GetTestByRowAndSiteIdx(test_idx, site_idx);  // Get a pointer to the test

                // Only room for 16 sites
                if (line_count > 16)
                    break;

                // Make sure the test exists on this site
                if (test_ptr != NULL){
                    ++line_count;

                    std::stringstream ss;
                    ss << std::setw(4)  << site;
                    ss << std::setw(9)  << test_ptr->GetRuns();
                    ss << std::setw(9)  << test_ptr->failCount;
                    ss << std::setprecision(m_prefs->GetPrecision()) << std::fixed;
                    ss << std::setw(14) << test_ptr->min;
                    ss << std::setw(14) << test_ptr->mean;
                    ss << std::setw(14) << test_ptr->max;
                    ss << std::setw(14) << test_ptr->range;
                    ss << std::setw(14) << test_ptr->std;
                    ss << std::setw(13) << test_ptr->cp;
                    ss << std::setw(13) << test_ptr->cpk;
                    ss << std::setw(8)  << test_ptr->units;
                    std::string siteStats = ss.str();

                    HPDF_Page_ShowText    (stats_page[page_count], siteStats.c_str());
                    HPDF_Page_MoveTextPos (stats_page[page_count], 0, -10);
                }
            } //site loop
            HPDF_Page_EndText       (stats_page[page_count]);

            /*
             * ---- INSERT GRAPHICS ----
             * Letter = 792x612 pixels (landscape)
             */
            // Put box around limits
            HPDF_Page_SetLineWidth  (stats_page[page_count], 1);
            HPDF_Page_SetRGBStroke  (stats_page[page_count], 0, 129./255., 198./255.);      //LTXC blue
            HPDF_Page_Rectangle     (stats_page[page_count], width-144, height-55, 130, 35);
            HPDF_Page_Stroke        (stats_page[page_count]);

            // Insert TREND plot
            image = HPDF_LoadPngImageFromFile (pdf, file_trend);
            HPDF_Page_DrawImage (stats_page[page_count], image, 15, 45, HPDF_Image_GetWidth (image),
                            HPDF_Image_GetHeight (image));

            // Insert HISTOGRAM plot
            image = HPDF_LoadPngImageFromFile (pdf, file_hist);
            HPDF_Page_DrawImage (stats_page[page_count], image, 397, 45, HPDF_Image_GetWidth (image),
                            HPDF_Image_GetHeight (image));

            // Append company logo
            image = HPDF_LoadPngImageFromFile (pdf, logo_path.c_str());
            HPDF_Page_DrawImage (stats_page[page_count], image, 685, 10, HPDF_Image_GetWidth (image), HPDF_Image_GetHeight (image));

//              /* Check to see if user hit the Stop button */
//              if (myData->stopLoopRun == TRUE){
//                  printStatusBarBottom ("Stopping PDF file...", SB_WARNING, FALSE, myData);
//                  myData->stopLoopRun = FALSE;
//                  break;
//              }
            page_count++;
        } //test loop
        if (m_frame->GetPdfDebug()) printf("Finished statistics for all tests/pages\n");
        if (m_frame->GetPdfDebug()) printf("Creating Cpk summary with hyperlinks\n");

        /*
         * Now that we've filled out all the statistics pages,
         * go back and create the Cpk summary page with hyperlinks
         */
        // CPK PAGE
        HPDF_Page_BeginText         (cpkPage);
        HPDF_Page_SetFontAndSize    (cpkPage, helv_font,  28);
//      HPDF_Page_SetRGBFill        (cpkPage, 0, 129./255., 198./255.); //LTXC Blue
//      HPDF_Page_SetRGBFill        (cpkPage, 1., 182./255., 3./255.);  //LTXC yellow
        HPDF_Page_SetRGBFill        (cpkPage, 0, 0, 0);  //Black
        text_w = HPDF_Page_TextWidth(cpkPage, "Cpk Summary");
        HPDF_Page_TextOut           (cpkPage, ((width-text_w) / 2), (height-50),    "Cpk Summary");
        HPDF_Page_SetRGBFill        (cpkPage, 0, 0, 0);  //Black
//      HPDF_Page_SetFontAndSize    (cpkPage, helv_font,  12);
//      text_w = HPDF_Page_TextWidth(cpkPage, "(lowest 30)");
//      HPDF_Page_TextOut           (cpkPage, ((width-text_w) / 2), (height-65),    "(lowest 30)");

        // Print CPK table
        HPDF_Page_SetFontAndSize    (cpkPage, times_b_font, 12);
        text_w = HPDF_Page_TextWidth(cpkPage, header3);
        HPDF_Page_TextOut           (cpkPage, 45, (height-85),  header3);
        HPDF_Page_SetFontAndSize    (cpkPage, cour_font, 11);
        HPDF_Page_MoveTextPos       (cpkPage, -35, -15);
        HPDF_Page_SetRGBFill        (cpkPage, 0, 0, 1.0);  //Blue

        for (i=0; i < SUMMARY_SIZE; i++){
            // Array was initialized with inf
            if (isinf(stats[i].value))
                break;

            // Remove '/' from test name and cap the string length
            pos = stats[i].test_ptr->tname.find('/');
            if (pos > 18)
                pos = 18;
            test_name = stats[i].test_ptr->tname.substr(0,pos);

            // Create statistics table
            std::stringstream ss;
            ss.str("");
            ss << std::setw(12) << stats[i].test_ptr->tnum;
            ss << std::setw(7)  << stats[i].site;
            ss << std::setprecision(m_prefs->GetPrecision()) << std::fixed;
            ss << std::setw(14) << stats[i].test_ptr->range;
            ss << std::setw(14) << stats[i].test_ptr->std;
            ss << std::setw(14) << stats[i].test_ptr->cp;
            std::string cpkStats1 = ss.str();

            ss.str("");
            ss << std::setprecision(m_prefs->GetPrecision()) << std::fixed;
            ss << std::setw(14) << stats[i].test_ptr->cpk;
            std::string cpkStats2 = ss.str();

            ss.str("");
            ss << std::setw(8)  << stats[i].fails;
            ss << std::setw(9)  << stats[i].test_ptr->units;
            ss << std::setw(20) << test_name;
            std::string cpkStats3 = ss.str();

            // Add hyperlinks
            tp = HPDF_Page_GetCurrentTextPos (cpkPage);
//          HPDF_Page_ShowText      (cpkPage, site_stats);
            HPDF_Page_SetRGBFill    (cpkPage, 0, 0, 1.0);   // Blue
            HPDF_Page_ShowText      (cpkPage, cpkStats1.c_str());
//          HPDF_Page_SetFontAndSize(cpkPage, cour_b_font, 11);
            HPDF_Page_SetRGBFill    (cpkPage, 0, 0, 0.6);  // Change color of the Cpk column
//          HPDF_Page_SetRGBFill        (cpkPage, 0, 129./255., 198./255.); //LTXC Blue
            HPDF_Page_ShowText      (cpkPage, cpkStats2.c_str());
            HPDF_Page_SetFontAndSize(cpkPage, cour_font, 11);
            HPDF_Page_SetRGBFill    (cpkPage, 0, 0, 1.0);   // Blue
            HPDF_Page_ShowText      (cpkPage, cpkStats3.c_str());
            rect.left   = tp.x - 4;
            rect.bottom = tp.y - 4;
            rect.right  = HPDF_Page_GetCurrentTextPos (cpkPage).x + 4;
            rect.top    = tp.y + 10;
            dst   = HPDF_Page_CreateDestination (*stats[i].page);
            annot = HPDF_Page_CreateLinkAnnot   (cpkPage, rect, dst);
            HPDF_LinkAnnot_SetHighlightMode     (annot, HPDF_ANNOT_INVERT_BOX);
            HPDF_LinkAnnot_SetBorderStyle       (annot, 0, 0, 0);

            HPDF_Page_MoveTextPos   (cpkPage, 0, -15);
        }

        HPDF_Page_EndText           (cpkPage);

        // Draw horizontal separator for Cpk summary
        HPDF_Page_SetRGBStroke  (cpkPage, 1., 182./255., 3./255.);      //LTXC yellow
        HPDF_Page_SetLineWidth  (cpkPage, 1);
        HPDF_Page_MoveTo        (cpkPage, 48,  height-88);
        HPDF_Page_LineTo        (cpkPage, 745, height-88);
        HPDF_Page_Stroke        (cpkPage);

        // Append company logo
        image = HPDF_LoadPngImageFromFile (pdf, logo_path.c_str());
        HPDF_Page_DrawImage (cpkPage, image, 662, 10, HPDF_Image_GetWidth (image),
                HPDF_Image_GetHeight (image));

        // Start an indeterminate progress bar
        update_progress.SetInt(START_PULSE);
        update_progress.SetString("Writing PDF file...");
        m_owner->AddPendingEvent(update_progress);  // send event to main thread
        if (m_frame->GetPdfDebug()) printf("Writing PDF file...\n");

        // Write the file
        HPDF_SaveToFile (pdf, filename.c_str());
        if (m_frame->GetPdfDebug()) printf("Wrote PDF file\n");

        // Stop the indeterminate progress bar
        update_progress.SetInt(STOP_PULSE);
        update_progress.SetString(" ");
        m_owner->AddPendingEvent(update_progress);  // send event to main thread

        // Restore user's plot_all_sites setting
        m_prefs->SetShowAllSites(temp_plot_all_sites);

        // Clear page memory
        if (m_frame->GetPdfDebug()) printf("Clearing page memory...\n");
        delete [] stats_page;
        if (m_frame->GetPdfDebug()) printf("Page memory cleared\n");

       } catch (...) {
        HPDF_Free (pdf);
        return (false);
        }

    HPDF_Free (pdf);
    return (true);
}

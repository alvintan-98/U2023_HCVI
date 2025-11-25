/////////////////////////////////////////////////////////////////////////////
// Name:        rts_prefs.cpp
// Purpose:     Load/Save application preferences to disk
// Author:      Rick Mancuso
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#ifndef RTS_PREFS_H
#include <rts_prefs.h>
#endif

#include <wx/tokenzr.h>
#include <unistd.h>
#include <fstream>

using namespace std;

RTSPrefs::RTSPrefs(const wxString &pathToPrefFile)
  : m_user_app_defaults_file(pathToPrefFile)
  , m_loop_runs(30)
  , m_delay(200)
  , m_precision(3)
  , m_white_bg(true)
  , m_show_all_sites(true)
  , m_trend_show_mean(false)
  , m_hist_show_mean(false)
  , m_show_grid(true)
  , m_trend_zoom(false)
  , m_hist_zoom(false)
  , m_merge_duplicates(false)
  , m_mpr_physical(true)
  , m_mpr_logical(false)
  , m_horiz_sash(300)
  , m_vert_sash(400)
  , m_mpr_channel(false)
  , m_flag_stats(false)
  , m_lower_flag_val(0.0)
  , m_upper_flag_val(2.0)
  , m_flag_type(FLAG_CPK)
  , m_hist_curve_fit(false)
  , m_pdf_test_range_text(wxT(""))
  , m_pdf_test_range_rb(false)
  , m_pdf_append_pin_cb(true)
  , m_pdf_trend_zoom_cb(false)
  , m_pdf_trend_mean_cb(false)
  , m_pdf_hist_zoom_cb(false)
  , m_hist_cdf(false)
  , m_hasPreferences(false)
  , m_cpk_target(2.0)
  , m_linearize_db(false)
{
	for (int col=0; col < NUM_COLS; col++){
		rts_cols.visible [col] = true;		// Set all columns visible by default
		rts_cols.location[col] = col;
	}

	// Set column default widths
	rts_cols.width[COL_INDEX] 	= 68;
	rts_cols.width[COL_TNUM]	= 94;
	rts_cols.width[COL_LLIM]	= 80;
	rts_cols.width[COL_HLIM]	= 80;
	rts_cols.width[COL_MIN]		= 75;
	rts_cols.width[COL_MEAN]	= 75;
	rts_cols.width[COL_MAX]		= 75;
	rts_cols.width[COL_RANGE]	= 75;
	rts_cols.width[COL_STD]		= 83;
	rts_cols.width[COL_CP] 		= 75;
	rts_cols.width[COL_CPK]		= 75;
	rts_cols.width[COL_RUNS]	= 63;
	rts_cols.width[COL_FAILS]	= 63;
	rts_cols.width[COL_UNITS]	= 60;
	rts_cols.width[COL_TNAME]	= 150; // This column will autosize to fill the window if it has room
}


RTSPrefs::~RTSPrefs()
{
}


/**
 * @brief Load application preferences from app-defaults file
 */
bool RTSPrefs::LoadAppPreferences(bool load_only_columns)
{
	string		buf;
	wxString	wx_buf;
	bool		file_exists = false;
	ifstream	fin;
	int			dummy;

	// Open app-defaults file
	fin.open(m_user_app_defaults_file.c_str(), ios::in);

	// Check if app-defaults file exists, else return
	if (fin.is_open()){
		file_exists = true;
	}
	else{
		fin.close();
//		cout << "app-defaults file doesn't exist!\n";
		return (false);
	}

	while (!fin.eof()){
		fin >> buf;
		if (!load_only_columns){
			if (buf == "geometry:"){
				fin >> m_win_size.x >> m_win_size.y >> m_win_pos.x >> m_win_pos.y;
			}
			if (buf == "windowSashes:"){
				fin >> m_horiz_sash >> m_vert_sash;
			}
			if (buf == "loops:"){
				fin >> m_loop_runs;
			}
			if (buf == "loopDelay:"){
				fin >> m_delay;
			}
			if (buf == "displayPrecision:"){
			    fin >> m_precision;
			}
			if (buf == "mergeDuplicates:"){
				fin >> m_merge_duplicates;
			}
			if (buf == "linearizeCalcs:"){
				fin >> m_linearize_db;
			}
			if (buf == "plotWhiteBackground:"){
				fin >> m_white_bg;
			}
			if (buf == "plotShowGrid:"){
				fin >> m_show_grid;
			}
			if (buf == "plotShowAllSites:"){
				fin >> m_show_all_sites;
			}
			if (buf == "trendShowMean:"){
				fin >> m_trend_show_mean;
			}
			if (buf == "trendZoomData:"){
				fin >> m_trend_zoom;
			}
			if (buf == "histShowMean:"){
				fin >> m_hist_show_mean;
			}
			if (buf == "histZoomData:"){
				fin >> m_hist_zoom;
			}
			if (buf == "flagStatistics:"){
				fin >> m_flag_stats;
			}
			if (buf == "flagType:"){
				fin >> m_flag_type;
			}
			if (buf == "flagLower:"){
				fin >> m_lower_flag_val;
			}
			if (buf == "flagUpper:"){
				fin >> m_upper_flag_val;
			}
		}
		if (buf == "colIndex:"){
			fin >> rts_cols.visible[COL_INDEX] >> rts_cols.width[COL_INDEX] >> rts_cols.location[COL_INDEX];
		}
		if (buf == "colTnum:"){
			fin >> rts_cols.visible[COL_TNUM] >> rts_cols.width[COL_TNUM] >> rts_cols.location[COL_TNUM];
		}
		if (buf == "colLlim:"){
			fin >> rts_cols.visible[COL_LLIM] >> rts_cols.width[COL_LLIM] >> rts_cols.location[COL_LLIM];
		}
		if (buf == "colHlim:"){
			fin >> rts_cols.visible[COL_HLIM] >> rts_cols.width[COL_HLIM] >> rts_cols.location[COL_HLIM];
		}
		if (buf == "colMin:"){
			fin >> rts_cols.visible[COL_MIN] >> rts_cols.width[COL_MIN] >> rts_cols.location[COL_MIN];
		}
		if (buf == "colMean:"){
			fin >> rts_cols.visible[COL_MEAN] >> rts_cols.width[COL_MEAN] >> rts_cols.location[COL_MEAN];
		}
		if (buf == "colMax:"){
			fin >> rts_cols.visible[COL_MAX] >> rts_cols.width[COL_MAX] >> rts_cols.location[COL_MAX];
		}
		if (buf == "colRange:"){
			fin >> rts_cols.visible[COL_RANGE] >> rts_cols.width[COL_RANGE] >> rts_cols.location[COL_RANGE];
		}
		if (buf == "colStd:"){
			fin >> rts_cols.visible[COL_STD] >> rts_cols.width[COL_STD] >> rts_cols.location[COL_STD];
		}
		if (buf == "colCp:"){
			fin >> rts_cols.visible[COL_CP] >> rts_cols.width[COL_CP] >> rts_cols.location[COL_CP];
		}
		if (buf == "colCpk:"){
			fin >> rts_cols.visible[COL_CPK] >> rts_cols.width[COL_CPK] >> rts_cols.location[COL_CPK];
		}
		if (buf == "colRuns:"){
			fin >> rts_cols.visible[COL_RUNS] >> rts_cols.width[COL_RUNS] >> rts_cols.location[COL_RUNS];
		}
		if (buf == "colFails:"){
			fin >> rts_cols.visible[COL_FAILS] >> rts_cols.width[COL_FAILS] >> rts_cols.location[COL_FAILS];
		}
		if (buf == "colUnits:"){
			fin >> rts_cols.visible[COL_UNITS] >> rts_cols.width[COL_UNITS] >> rts_cols.location[COL_UNITS];
		}
		// Don't read in the Tname col width because we're going to auto-size it to a larger
		// window anyway
		if (buf == "colTname:"){
			fin >> rts_cols.visible[COL_TNAME] >> dummy >> rts_cols.location[COL_TNAME];
//			fin >> rts_cols.visible[COL_TNAME] >> rts_cols.width[COL_TNAME] >> rts_cols.location[COL_TNAME];
		}
	}

	fin.close();

	// We successfully loaded the preferences file
    m_hasPreferences = true;

	return(file_exists);
}


/**
 * @brief Save application preferences to app-defaults file
 */
bool RTSPrefs::SaveAppPreferences()
{
	string		buf, buf2;
	wxString	wx_buf;
	ofstream	fout;

	// Open the app-defaults file
	fout.open(m_user_app_defaults_file.c_str(), ios::out);

	// Check if app-defaults file was opened successfully, else return
	if (!fout.is_open())
    {
		fout.close();
		cout << "can't create app-defaults file!\n";
		return false;
	}

	// Save geometry
	fout << "geometry: " << m_win_size.x << " " << m_win_size.y << " " << m_win_pos.x << " " << m_win_pos.y << endl;

	// Save window sash sizes
	fout << "windowSashes: " << m_horiz_sash << " " << m_vert_sash << endl;

	// Save number of loops
	fout << "loops: " << m_loop_runs << endl;

	// Save loop delay
	fout << "loopDelay: " << m_delay << endl;

	// Save precision
    fout << "displayPrecision: " << m_precision << endl;

	// Save merge duplicates
	fout << "mergeDuplicates: " << m_merge_duplicates << endl;

    // Save linearize dB calculations
	fout << "linearizeCalcs: " << m_linearize_db << endl;

	// Save plot preferences
	fout << "plotWhiteBackground: " << m_white_bg 		 << endl;
	fout << "plotShowGrid: "        << m_show_grid 		 << endl;
	fout << "plotShowAllSites: "    << m_show_all_sites  << endl;
	fout << "trendShowMean: " 		<< m_trend_show_mean << endl;
	fout << "trendZoomData: " 		<< m_trend_zoom 	 << endl;
	fout << "histShowMean: " 		<< m_hist_show_mean  << endl;
	fout << "histZoomData: " 		<< m_hist_zoom 		 << endl;

	fout << "flagStatistics: "		<< m_flag_stats		 << endl;
	fout << "flagType: " 			<< m_flag_type 		 << endl;
	fout << "flagLower: "	 		<< m_lower_flag_val	 << endl;
	fout << "flagUpper: "	 		<< m_upper_flag_val	 << endl;

	fout << "colIndex: " << rts_cols.visible[COL_INDEX] << " " << rts_cols.width[COL_INDEX] << " " << rts_cols.location[COL_INDEX] << endl;
	fout << "colTnum: "  << rts_cols.visible[COL_TNUM]  << " " << rts_cols.width[COL_TNUM]  << " " << rts_cols.location[COL_TNUM]  << endl;
	fout << "colLlim: "  << rts_cols.visible[COL_LLIM]  << " " << rts_cols.width[COL_LLIM]  << " " << rts_cols.location[COL_LLIM]  << endl;
	fout << "colHlim: "  << rts_cols.visible[COL_HLIM]  << " " << rts_cols.width[COL_HLIM]  << " " << rts_cols.location[COL_HLIM]  << endl;
	fout << "colMin: "   << rts_cols.visible[COL_MIN]   << " " << rts_cols.width[COL_MIN]   << " " << rts_cols.location[COL_MIN]   << endl;
	fout << "colMean: "  << rts_cols.visible[COL_MEAN]  << " " << rts_cols.width[COL_MEAN]  << " " << rts_cols.location[COL_MEAN]  << endl;
	fout << "colMax: "   << rts_cols.visible[COL_MAX]   << " " << rts_cols.width[COL_MAX]   << " " << rts_cols.location[COL_MAX]   << endl;
	fout << "colRange: " << rts_cols.visible[COL_RANGE] << " " << rts_cols.width[COL_RANGE] << " " << rts_cols.location[COL_RANGE] << endl;
	fout << "colStd: "   << rts_cols.visible[COL_STD]   << " " << rts_cols.width[COL_STD]   << " " << rts_cols.location[COL_STD]   << endl;
	fout << "colCp: "    << rts_cols.visible[COL_CP]    << " " << rts_cols.width[COL_CP]    << " " << rts_cols.location[COL_CP]    << endl;
	fout << "colCpk: "   << rts_cols.visible[COL_CPK]   << " " << rts_cols.width[COL_CPK]   << " " << rts_cols.location[COL_CPK]   << endl;
	fout << "colRuns: "  << rts_cols.visible[COL_RUNS]  << " " << rts_cols.width[COL_RUNS]  << " " << rts_cols.location[COL_RUNS]  << endl;
	fout << "colFails: " << rts_cols.visible[COL_FAILS] << " " << rts_cols.width[COL_FAILS] << " " << rts_cols.location[COL_FAILS] << endl;
	fout << "colUnits: " << rts_cols.visible[COL_UNITS] << " " << rts_cols.width[COL_UNITS] << " " << rts_cols.location[COL_UNITS] << endl;
	fout << "colTname: " << rts_cols.visible[COL_TNAME] << " " << rts_cols.width[COL_TNAME] << " " << rts_cols.location[COL_TNAME] << endl;

	fout.flush();
	fout.close();

    SetHasPreferences(true);

    // Save was successful
    return true;
}

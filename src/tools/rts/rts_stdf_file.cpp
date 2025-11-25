/////////////////////////////////////////////////////////////////////////////
// Name:        rts_stdf_file.cpp
// Purpose:     Class to read stdf files
// Author:      James Kondel
// Copyright:   (c) LTXC  2010
/////////////////////////////////////////////////////////////////////////////

#include "rts_stdf_file.h"
#include <float.h>
#ifndef RTS_MAIN_H
#include <rts_main.h>
#endif
#include <algorithm>

xDefaultData::xDefaultData()
{
    dataset = false;

    tnum 			= 0;
    common_scale 	= 0;
    llim 			= 0.0;
    hlim 			= 0.0;
    units 			= "";		/* Units */
    tname 			= "";
    llimFlag 		= 1;		/* TRUE if lower limit not present */
    hlimFlag 		= 1;		/* TRUE if upper limit not present */
    decibel_flag	= 0;
    milli_decibel_flag	= 0;
}

xDefaultData::~xDefaultData()
{
}


xStdfFile::xStdfFile(const string &filename)
{
    /*Initialize data structure*/
    GlobalDefaultData.clear();
    global_tnum_index_map.clear();
    pinmap_idx_to_name.clear();
    
    global_tnum_pmr_index_map.clear();
    
    global_mpr_tnum_tname_map.clear(); ///I WANT TO REMOVE THIS!

    byteswap = 0; //endian type
    rec_len = 0;
    rec_type = 0;
    rec_sub = 0;
    got_header_data = 0;
    far_found = 0;
    m_current_file_size = 0;
    m_current_position = 0;
    stdf_file = NULL;
    use_progress_bar = false;
    m_extendedSites  = false;

    setup_time = "";
    start_time = "";
    lot_id = "";
    sublot_id = "";
    part_type = "";
    prog_name = "";
    tester_type = "";
    workstation_name = "";
    os_type = "";
    os_ver = "";
    m_found_first_site = false;
    m_stdf_record_count = 0;
    m_wrrWaferID    = "";
    m_wrrFabWaferID = "";

    ClearSites();

    cpu_type = CPU_x86;
    endian_workstation = is_bigendian();
    endian_file = endian_workstation;

    if (filename != "")
        ReadFullFile(filename);

    if(GetStdfDebug()) printf("Num EOT's = %u\n", GetNumEOT());
}


#if SHOW_PROGRESS_BAR
xStdfFile::xStdfFile(MainFrame &frame, RTSPrefs *prefs)
    : m_owner ( (wxEvtHandler*)&frame ), m_frame(&frame), m_prefs(prefs), use_progress_bar(true)
#else
xStdfFile::xStdfFile() : use_progress_bar(false)
#endif
{
    GlobalDefaultData.clear();
    global_tnum_index_map.clear();
    pinmap_idx_to_name.clear();
    global_tnum_pmr_index_map.clear();
    
    global_mpr_tnum_tname_map.clear(); ///I WANT TO REMOVE THIS!


    byteswap = 0; //endian type
    rec_len = 0;
    rec_type = 0;
    rec_sub = 0;
    got_header_data = 0;
    far_found = 0;
    m_current_file_size = 0;
    m_current_position = 0;
    stdf_file = NULL;

    setup_time = "";
    start_time = "";
    lot_id = "";
    sublot_id = "";
    part_type = "";
    prog_name = "";
    tester_type = "";
    workstation_name = "";
    os_type = "";
    os_ver = "";
    m_found_first_site = false;
    m_stdf_record_count = 0;
    m_wrrWaferID    = "";
    m_wrrFabWaferID = "";
    m_extendedSites = false;

    ClearSites();

    cpu_type = CPU_x86;
    endian_workstation = is_bigendian();
    endian_file = endian_workstation;
}


xStdfFile::~xStdfFile()
{
    if(GetStdfDebug()) printf("Destroying STDF File!!!!!\n");
    ClosePartialFile();
    GlobalDefaultData.clear();
    global_tnum_index_map.clear();
    pinmap_idx_to_name.clear();
    global_tnum_pmr_index_map.clear();
    
    global_mpr_tnum_tname_map.clear(); ///I WANT TO REMOVE THIS!
}


void xStdfFile::Cleanup()
{
    xTestProgram::Cleanup();

    ClosePartialFile();

    GlobalDefaultData.clear();
    global_tnum_index_map.clear();

    byteswap = 0; //endian type
    rec_len = 0;
    rec_type = 0;
    rec_sub = 0;
    got_header_data = 0;
    far_found = 0;
    m_current_file_size = 0;
    m_current_position = 0;
    stdf_file = NULL;

    setup_time = "";
    start_time = "";
    lot_id = "";
    sublot_id = "";
    part_type = "";
    prog_name = "";
    tester_type = "";
    workstation_name = "";
    os_type = "";
    os_ver = "";
    m_found_first_site = false;
    m_stdf_record_count = 0;
    m_wrrWaferID    = "";
    m_wrrFabWaferID = "";
    m_extendedSites = false;

    ClearSites();

    cpu_type = CPU_x86;
    endian_workstation = is_bigendian();
    endian_file = endian_workstation;

    pinmap_idx_to_name.clear();
    global_tnum_pmr_index_map.clear();
    
    global_mpr_tnum_tname_map.clear(); ///I WANT TO REMOVE THIS!
}


int xStdfFile::ClosePartialFile() //close the file
{
    int sts = STS_OK;

    if(stdf_file)
    {
        sts=fclose(stdf_file);
        stdf_file = NULL;
    }
    return(sts);
}


/*
 * Reads an open stdf file to the end
 * Returns:
 * 	current file size, if successful
 *  an error code, if unsuccessful
 */
signed int xStdfFile::ReadPartialFile()
{
    int sts = STS_OK;

    if (stdf_file == NULL)	//We havent opened the file yet
    {
        printf("File not open!\n");
        return(FILE_READ_ERROR);
    }	//Else the file is already open, just read it

    sts = parse_stdf(false);
    if(sts != STS_OK)
    {
        printf("STDF File Read Error. Closing the file\n");
        fclose(stdf_file);
        stdf_file = NULL;
    }
    return(m_current_file_size);
}


/*
 * Reads an open stdf file to the end
 * Returns:
 * 	current file size, if successful
 *  an error code, if unsuccessful
 */
signed int xStdfFile::ReadPartialFile(string filename)
{
    int sts = STS_OK;

    if (stdf_file == NULL)	//We havent opened the file yet
    {
        /*0pen the file for reading bytes*/
        stdf_file = fopen (filename.c_str(), "rb");
        if (stdf_file == NULL)
        {
//			printf("Error opening file\n");
            return(FILE_READ_ERROR);
        }

        byteswap = 0;
        rec_len = 0;
        rec_type = 0;
        rec_sub = 0;
        got_header_data = 0;
        far_found = 0;
        m_current_file_size = 0;
        m_current_position = 0;
    }	//Else the file is already open, just read it

    sts = parse_stdf(false);
    if(sts != STS_OK)
    {
        printf("STDF File Read Error. Closing the file\n");
        fclose(stdf_file);
        stdf_file = NULL;
    }
    return(m_current_file_size);
}


int xStdfFile::ReadFullFile(string filename)
{
    int sts = STS_OK;

    /*0pen the file for reading bytes*/
    stdf_file = fopen (filename.c_str(), "rb");
    if (stdf_file == NULL)
    {
        printf("Error opening file!!\n");
        return(FILE_READ_ERROR);
    }

    //Going to initialize this stuff so that we can read in multiple files
    //to the same test_program structure. This will allow analyzing multiple
    //lots as one group.
    byteswap = 0; //endian type
    rec_len = 0;
    rec_type = 0;
    rec_sub = 0;
    got_header_data = 0;
    far_found = 0;
    m_current_file_size = 0;
    m_current_position = 0;

    sts = parse_stdf(true);

    if(sts != STS_OK)
    {
        fprintf(stderr, "STDF File Read Error\n");
    }

    fclose(stdf_file);
    stdf_file = NULL;

    // Make sure we found a valid header
    if(far_found == 0)
    {
        fprintf(stderr, "Error with stdf file:: Header not found!\n");
        return(FILE_READ_ERROR);
    }

    //Build up the row_to_test map, which is important for the treeview
    //SORT_WHATEVA just skips all the sorting stuff, and leaves the site as-is, in whatever order the tests appeared
    sts = SortTestsOnSite(DEFAULT_SORT_SITE_IDX, COL_NONE, SORT_DOWN);

    return(sts);
}

//This is the main function loop that parses the STDF file for records that we care about.
//We only parse records that are relevant to what we need to do in the stats tool and tried to keep this to a minimum
//It will keep track of file pointers so that it can be repetitively called on a open and growing file.
//NOTE: This is essentially a parametric test parser only. Everything gets broken down to a PTR eventually.
//The stats tool wasn't intended to display functional test information.
int xStdfFile::parse_stdf(bool progress_bar)
{
    int sts = STS_OK;
    fpos_t  current_fpos;
    long file_size;
    unsigned short REC_LEN;  //2 bytes
    unsigned short REC_TYPE; //should be one byte
    unsigned short REC_SUB;  //should be one byte
    size_t result;
    int record_type;
    signed int byte_read;	//Had to change this to a LONG to put in the MPR.
    signed int record_offset;
    double   progress_fraction;
    int		 x_percent;

    endian_workstation = is_bigendian();
    if(endian_workstation == BIG_ENDIAN_FLAG)
    {
        if(GetStdfDebug()) printf("Workstation is Big Endian\n");
    } else
    {
        if(GetStdfDebug()) printf("Workstation is Little Endian\n");
    }

    if(!stdf_file)
    {
        printf("xStdfFile::parse_stdf()-> ERROR: STDF file not open. Please open it for me!\n");
        return(FILE_READ_ERROR);
    }
    m_current_position = ftell(stdf_file);

    if(GetStdfDebug()) printf("Current position is = %li\n", m_current_position);

    /*Find the current size of the file*/
    sts = fgetpos (stdf_file, &current_fpos);
    fseek(stdf_file, 0, SEEK_END);
    file_size = ftell (stdf_file);

    /*The file is shrinking, can't have that*/
    if (file_size < m_current_file_size)
    {
        printf("ERROR: STDF file is shrinking.\n");
        return(FILE_READ_ERROR);
    }
    m_current_file_size = file_size;

    sts = fsetpos(stdf_file, &current_fpos);

    if(GetStdfDebug()) printf("File size (bytes) is = %li\n\n\n", file_size);

    // Setup progress bar update event
#if SHOW_PROGRESS_BAR
    wxCommandEvent update_progress (wxEVT_UPDATE_PROGRESS_BAR);
#endif
    // Set progress bar to update every x_percent
    x_percent = 1;

    while(!feof(stdf_file))		//loop over entire file for each record
    {
        REC_LEN  = rec_len;
        REC_TYPE = rec_type;
        REC_SUB  = rec_sub;
        byte_read = 0;

        m_current_position = ftell(stdf_file);

        // Update progress bar
#if SHOW_PROGRESS_BAR
        if (use_progress_bar) {
            if (progress_bar )
            {
                progress_fraction = 100.*(double)m_current_position/(double)(file_size);

                if ((progress_fraction) >= (double)x_percent) {
                    wxString progress_text;
                    if (m_frame->GetLoadFileIndex()) {
                        progress_text = wxString::Format("Loading file %d .. %d%% ", m_frame->GetLoadFileIndex(), (int)progress_fraction);
                    }
                    else
                        progress_text = wxString::Format("Loading %d%% ", (int)progress_fraction);
                    update_progress.SetInt((int)progress_fraction);
                    update_progress.SetString(progress_text);
                    m_owner->AddPendingEvent(update_progress);  // send event to main thread
                    x_percent++ ;
                }
            }
        }
#endif

        if (!got_header_data)	//Cant really do anything until we get the header data
        {
            /*Check to make sure the file is at least big enough to have the record headers*/
            if ((m_current_position + 4) > file_size)
            {
                break;
            }

            /*Get header info from current record*/
            result = fread(&REC_LEN, 2, 1, stdf_file);
            if (result != 1)
            {
                printf("Error reading\n");
                return (FILE_READ_ERROR);
            }
            result = fread(&REC_TYPE, 1, 1, stdf_file);
            if (result != 1)
            {
                printf("Error reading\n");
                return (FILE_READ_ERROR);
            }
            result = fread(&REC_SUB, 1, 1, stdf_file);
            if (result != 1)
            {
                printf("Error reading\n");
                return (FILE_READ_ERROR);
            }

            /*Determine what type of record this is*/
            record_type = stdf_record_type(REC_TYPE, REC_SUB);

            if(GetStdfDebug()) printf("RECORD_TYPE = %i\n", record_type);

            rec_len		=REC_LEN;
            rec_type	=REC_TYPE;
            rec_sub		=REC_SUB;
            got_header_data = TRUE;
            byte_read = 0;
        }
        else
        {
            REC_LEN  = rec_len;
            REC_TYPE = rec_type;
            REC_SUB  = rec_sub;
            byte_read = 0;

            /*Determine what type of record this is*/
            record_type = stdf_record_type(REC_TYPE, REC_SUB);

            if(!far_found)	//until we get data from the FAR we dont know if the byteswap is correct
            {
                if ((m_current_position + 2) > file_size)
                {
                    break;
                }
            }
            else	//we have read in the FAR and have the byteswap all sorted out
            {
                if(byteswap)
                    REC_LEN = byteSwapperUshort(REC_LEN);
                if(GetStdfDebug()) printf("\n");

                if(GetStdfDebug()) printf("Rec Len at check %u\n", REC_LEN);
                if(GetStdfDebug()) printf("Current Position %li\n", m_current_position);
                if(GetStdfDebug()) printf("file_size %ld\n", file_size);

                /* Make sure the file is long enough for a full record */
                if ((m_current_position + REC_LEN) > file_size)
                {
                    if(GetStdfDebug()) printf("*********BREAK**\n");
                    break;
                }
            }

            //******************************************************
            // FAR
            //******************************************************
            if (record_type == FAR)  //we know the FAR is 2 char
            {
                far_found = TRUE;
                byteswap = 0;

                sts = readFar();
                if(sts != STS_OK)
                {
                    printf("Error reading\n");
                    return (FILE_READ_ERROR);
                }
                byte_read = 2;
                if(byteswap)
                    REC_LEN = byteSwapperUshort(REC_LEN);
            }

            //******************************************************
            // PIR (Part Information Record)
            //******************************************************
            if (record_type == PIR)
            {
                if(GetStdfDebug()) printf("        <<-----------------------START OF RUN\n\n");

                // Read the PIR
                byte_read = readPir( REC_LEN );

                if (byte_read != REC_LEN)
                {
                    printf("PIR: Byte count mismatch.\n");
                    return(FILE_READ_ERROR);
                }
                else
                {
                    // Is this the first site found -- increment overall run number
                    if (!m_found_first_site)
                    {
                        IncrementStdfRunNumber();
                        m_found_first_site = true;
                    }

                    // Add site to the site list for this run
                    AddStdfSiteList(m_pirSiteNum, GetStdfRunNumber());

                    AddSite(m_pirSiteNum);
                    AddSite(ALL_SITES_SITE_NUM);

                    xSite *sitePtr = GetSiteRefBySiteNumber(m_pirSiteNum);
                    sitePtr->SetSiteRuns(sitePtr->GetSiteRuns()+1);

                    xSite *allSitePtr = GetSiteRefBySiteNumber(ALL_SITES_SITE_NUM);
                    if (allSitePtr->GetSiteRuns() < sitePtr->GetSiteRuns())
                        allSitePtr->SetSiteRuns(allSitePtr->GetSiteRuns()+1);
                }
            }

            //******************************************************
            // PRR (Part Results Record)
            //******************************************************
            if (record_type == PRR)
            {
                if(GetStdfDebug()) printf("        <<-----------------------END OF RUN\n\n");

                // Read the PRR
                byte_read = readPrr( REC_LEN );

                if (byte_read != REC_LEN)
                {
                    printf("PRR: Byte count mismatch.  Expected: %hu  Read: %d\n", REC_LEN, byte_read);
                    return(FILE_READ_ERROR);
                }

                // Fill any holes in the array, in case the site didn't run previously
                // Use missing/invalid data values from stdf v4 spec
                // Per spec:  HW bin doesn't have a missing data value, so use 65535 to match SW bin
                xSite *prrSiteRef = GetSiteRefBySiteNumber(m_prrSiteNum);
                if (prrSiteRef)
                {
                    signed int  previousRun = prrSiteRef->GetPartIDSize();
                    signed int  currentRun  = (signed int)GetStdfRunNumber();

                    if (currentRun - previousRun > 1)
                    {
                        // Store invalid data values for skipped runs
                        for (signed int i=0; i < (currentRun-previousRun-1); ++i)
                        {
                            prrSiteRef->AddPartID  ("");
                            prrSiteRef->AddHWBin   (PRR_INVALID_BIN);
                            prrSiteRef->AddSWBin   (PRR_INVALID_BIN);
                            prrSiteRef->AddWaferX  (PRR_INVALID_WAFER);
                            prrSiteRef->AddWaferY  (PRR_INVALID_WAFER);
                            prrSiteRef->AddTestTime(0);
                        }
                    }
                    // Store the new results
                    prrSiteRef->AddPartID  (m_prrPartID);
                    prrSiteRef->AddHWBin   (m_prrHWBin);
                    prrSiteRef->AddSWBin   (m_prrSWBin);
                    prrSiteRef->AddWaferX  (m_prrWaferX);
                    prrSiteRef->AddWaferY  (m_prrWaferY);
                    prrSiteRef->AddTestTime(m_prrTestTime);
                }

                // Reset the site found variable for the next run
                if (m_found_first_site)
                {// cout << "Record count before: " << GetStdfRecordCount(GetStdfRunNumber()) << "Record count after: " << m_stdf_record_count << endl;
                    SetStdfRecordCount(GetStdfRunNumber(), m_stdf_record_count);    // Save the final count into the struct
                    m_stdf_record_count = 0;
                    m_found_first_site = false;
                }

                // EOT found, increment counter
                unsigned int eots = GetNumEOT();
                ++eots;
                if(GetStdfDebug())  printf(" NUM of EOT's = %u\n", eots);
                SetNumEOT(eots);
            }
            
            //******************************************************
            // MIR
            //******************************************************
            if (record_type == MIR)
            {
                if(GetStdfDebug()) printf(" Found the MIR!!\n");
                byte_read = readMir(REC_LEN  );
                if(byte_read != REC_LEN)
                {
                    printf("MIR - byte count mismatch.\n");
                    return(FILE_READ_ERROR);
                }
            }
            //******************************************************
            // FTR
            //******************************************************
            if((record_type == FTR))
            {

                // printf("**Skipping FTR**\n");
            }
            //******************************************************
            // WRR (Wafer Results Record)
            //******************************************************
            if (record_type == WRR)
            {
                if(GetStdfDebug()) printf(" Found the WRR!!\n");

                // Read the WRR
                byte_read = readWrr( REC_LEN );
                if(byte_read != REC_LEN)
                {
                    printf("WRR - byte count mismatch.\n");
                    return(FILE_READ_ERROR);
                }
            }
            //******************************************************
            // WCR (Wafer Configuration Record)
            //******************************************************
            if (record_type == WCR)
            {
                if(GetStdfDebug()) printf(" Found the WCR!!\n");

                // Read the WCR
                byte_read = readWcr( REC_LEN );
                if(byte_read != REC_LEN)
                {
                    printf("WCR - byte count mismatch.\n");
                    return(FILE_READ_ERROR);
                }
            }
            //******************************************************
            // PMR
            //******************************************************
            if((record_type == PMR))
            {
                if(GetPmrDebug()) printf("\n");
                if(GetPmrDebug()) printf("PMR FOUND\n");

                unsigned short pinmap_index;
                PinInfo pin_info;
                string pin_name;

                byte_read = readPmr(REC_LEN , pinmap_index, &pin_info); //This is using the Physical Name for now ....
                if(byte_read != REC_LEN)
                {
                    printf("PMR - byte count mismatch. 1\n");
                    return(FILE_READ_ERROR);
                }

                switch(xTestProgram::GetMprRecordType())
                {
                case(MPR_PHYSICAL):
                    pin_name = pin_info.physical_name;
                    break;
                case(MPR_LOGICAL):
                    pin_name = pin_info.logical_name;
                    break;
                case(MPR_CHANNEL):
                    pin_name = pin_info.channel_name;
                    break;
                default:
                    pin_name = pin_info.physical_name;
                }

                if(GetPmrDebug()) printf("    ####### %u\n", pinmap_index);
                if(GetPmrDebug()) printf("    ####### %s\n", pin_name.c_str());

                //Put the pin into the map
                //We are going to make an assumption here to make things easier
                //The assumption is that the pin NAMES will be the same across all sites
                //And that we will only ever want to use the pin NAME.
                //I consider NAME to be what would be put into package tool, and not the actual tester resource.
                pinmap_idx_to_name.insert(pair<unsigned short, string>(pinmap_index, pin_name));
            }

            //******************************************************
            //  MPR
            //******************************************************
            if((record_type == MPR))
            {
                if(GetMprDebug()) printf("**NOT Skipping MPR**\n");

                if(GetPmrDebug()) printf("****New MPR****\n");
                if(GetMprDebug()) printf("RECORD LENGTH = %u\n", REC_LEN);
                byte_read = processMpr(REC_LEN);

                if(byte_read != REC_LEN)
                {
                    printf("MPR - byte count mismatch. 2\n");
                    return(FILE_READ_ERROR);
                }

                if(GetMprDebug()) printf("***\n\n");
            }

            //******************************************************
            //  PTR
            //******************************************************
            if (record_type == PTR)
            {
                //printf("**Skipping PTR**\n");

                if(GetStdfDebug()) printf("****New PTR****\n");
                byte_read = processPtr(REC_LEN);
                if(byte_read != REC_LEN)
                {
                    printf("PTR - byte count mismatch. 3\n");
                    return(FILE_READ_ERROR);
                }
            }
            
            //******************************************************
            // DTR
            //******************************************************
            if((record_type == DTR))
            {
                if(GetStdfDebug()) printf("\n");
                if(GetStdfDebug()) printf("DTR FOUND\n");
                
                if(GetStdfDebug()) printf("****New DTR****\n");
                byte_read = readDtr(REC_LEN);
            }            

            if(GetStdfDebug()) printf("Byte Read %i\n", byte_read);
            if(GetStdfDebug()) printf("Rec Len %u\n", REC_LEN);
            record_offset = REC_LEN - byte_read;
            sts = fseek(stdf_file, record_offset, SEEK_CUR);
            got_header_data 	= FALSE;
        }
    }
    return(sts);
}


/**
 * This method uses the variable set from the DTR to determine
 * whether or not to adjust the site number for extended sites beyond
 * 256.
 * 
 * This allows STDF v4 to address more than 256 sites.
 * 
 * This should be called anywhere the site and head number are read.
 * 
 * If m_extendedSites is not set, the site will be left untouched.
 */
unsigned int xStdfFile::calculateSite(unsigned char headNum, unsigned char site)
{
    unsigned int realSite = site;

    if (!m_extendedSites)
        return realSite;

    realSite = site + (((headNum-1) / 16) * 256);
    
    if(GetStdfDebug()) printf("ESC mode.  Site num adjusted to: %u\n", realSite);

    return realSite;
}


float  xStdfFile::byteSwapperFloat(float data)
{
    union {
        float f_data;
        unsigned char bytez[sizeof(float)];
    } indata, outdata;

    indata.f_data = data;
    outdata.bytez[3] = indata.bytez[0];
    outdata.bytez[2] = indata.bytez[1];
    outdata.bytez[1] = indata.bytez[2];
    outdata.bytez[0] = indata.bytez[3];
    return(outdata.f_data);
}

unsigned int  xStdfFile::byteSwapperUlong(unsigned int data)
{
    union {
        unsigned int f_data;
        unsigned char bytez[sizeof(unsigned int)];
    } indata, outdata;

    indata.f_data = data;
    outdata.bytez[3] = indata.bytez[0];
    outdata.bytez[2] = indata.bytez[1];
    outdata.bytez[1] = indata.bytez[2];
    outdata.bytez[0] = indata.bytez[3];
    return(outdata.f_data);

}

unsigned short  xStdfFile::byteSwapperUshort(unsigned short data)
{
    union {
        unsigned short f_data;
        unsigned char bytez[sizeof(unsigned short)];
    } indata, outdata;

    indata.f_data = data;
    outdata.bytez[1] = indata.bytez[0];
    outdata.bytez[0] = indata.bytez[1];

    return(outdata.f_data);
}

/*Returns type of record given the "record_type" and "record_sub" fields from
the file.*/
int xStdfFile::stdf_record_type(const unsigned short record_type, const unsigned short record_sub)
{
    switch (record_type) {

    case 0:	//File info

        if (record_sub == 10)
        {
            //printf("**FAR**\n");
            return(FAR);
        } else if (record_sub == 20)
        {
            //printf("**ATR**\n");
            return(ATR);
        }
        else
        {   //
            //printf("**UNKNOWN TYPE**\n");
            return(UNKNOWN_TYPE);
        }



        break;
    case 1: //Data per lot

        switch(record_sub)
        {
        case(10):
            //printf("**MIR**\n");
            return(MIR);
            break;
        case(20):
            //printf("**MRR**\n");
            return(MRR);
            break;
        case(30):
            //printf("**PCR**\n");
            return(PCR);
            break;
        case(40):
            //printf("**HBR**\n");
            return(HBR);
            break;
        case(50):
            //printf("**SBR**\n");
            return(SBR);
            break;
        case(60):
            //printf("**PMR**\n");
            return(PMR);
            break;
        case(62):
            //printf("**PGR**\n");
            return(PGR);
            break;
        case(63):
            //printf("**PLR**\n");
            return(PLR);
            break;
        case(70):
            //printf("**RDR**\n");
            return(RDR);
            break;
        case(80):
            //printf("**SDR**\n");
            return(SDR);
            break;
        default:
            //printf("**UNKNOWN_TYPE**\n");
            return(UNKNOWN_TYPE);
            break;

        }

        break;
    case 2:	//DATA Per Wafer
        switch(record_sub)
        {

        case 10:
            //printf("**WIR**\n");
            return(WIR);
            break;
        case 20:
            //printf("**WRR**\n");
            return(WRR);

            break;
        case 30:
            //printf("**WCR**\n");
            return(WCR);

            break;
        default:
            //printf("**UNKNOWN_TYPE**\n");
            return(UNKNOWN_TYPE);
            break;

        }


        break;
    case 5:	//DATA per part
        switch(record_sub)
        {

        case 10:
            //printf("**PIR**\n");
            return(PIR);
            break;
        case 20:
            //printf("**PRR**\n");
            return(PRR);

            break;
        default:
            //printf("**UNKNOWN_TYPE**\n");
            return(UNKNOWN_TYPE);
            break;

        }


        break;
    case 10://DATA per test
        switch(record_sub)
        {
        case 30:
            //printf("**TSR**\n");
            return(TSR);

            break;
        default:
            //printf("**UNKNOWN_TYPE**\n");
            return(UNKNOWN_TYPE);
            break;

        }


        break;
    case 15: //DATA per test execution
        switch(record_sub)
        {

        case 10:
            //printf("**PTR**\n");
            return(PTR);
            break;
        case 15:
            //printf("**MPR**\n");
            return(MPR);

            break;
        case 20:
            //printf("**FTR**\n");
            return(FTR);

            break;
        default:
            //	printf("**UNKNOWN_TYPE**\n");
            return(UNKNOWN_TYPE);
            break;

        }

        break;
    case 20:	//per program segment
        switch(record_sub)
        {

        case 10:
            //printf("**BPS**\n");
            return(BPS);
            break;
        case 20:
            //printf("**EPS**\n");
            return(EPS);

            break;
        default:
            //printf("**UNKNOWN_TYPE**\n");
            return(UNKNOWN_TYPE);
            break;

        }
        break;
    case 50:	//generic data
        switch(record_sub)
        {

        case 10:
            //printf("**GDR**\n");
            return(GDR);
            break;
        case 30:
            //	printf("**DTR**\n");
            return(DTR);

            break;
        default:
            //printf("**UNKNOWN_TYPE**\n");
            return(UNKNOWN_TYPE);
            break;

        }

        break;

    default:
        // printf("**UNKNOWN_TYPE**\n");
        return(UNKNOWN_TYPE);
        break;
    }
}

//Breaks a MPR down into multiple PTR's and inserts the data
signed int xStdfFile::processMpr(const unsigned short record_length)
{
    signed int byte_read;
    int sts = STS_OK;

    MultiParametricTestRecord ScratchTestRecord;
    ParametricTestRecord ScratchPTR;
        
    //Oct 18, 2011
    //Initialize Various MPR items...
    ScratchTestRecord.test_num = 0;
    ScratchTestRecord.head_num = 0;
    ScratchTestRecord.site_num = 0;
    ScratchTestRecord.test_flag = 0;
    ScratchTestRecord.parm_flag = 0;

    ScratchTestRecord.rtn_icnt = 0;
    ScratchTestRecord.rslt_cnt = 0;

    ScratchTestRecord.rtn_stat.clear();
    ScratchTestRecord.rtn_rslt.clear();

    ScratchTestRecord.test_text	[0] = '\0';
    ScratchTestRecord.alarm_id	[0] = '\0';

   
	ScratchTestRecord.results_scale = 0;
    ScratchTestRecord.llim_scale = 0;
    ScratchTestRecord.ulim_scale = 0;

    ScratchTestRecord.llim = 0.0;
    ScratchTestRecord.ulim = 0.0;

    ScratchTestRecord.start_in = 0.0;
    ScratchTestRecord.incr_in = 0.0;

	ScratchTestRecord.rtn_indx.clear();

    ScratchTestRecord.unitz   		[0] = '\0';
    ScratchTestRecord.unitz_in   	[0] = '\0';

    ScratchTestRecord.lfmt   		[0] = '\0';
    ScratchTestRecord.ufmt   		[0] = '\0';
	ScratchTestRecord.rfmt   		[0] = '\0';

	ScratchTestRecord.lspec = 0.0;
    ScratchTestRecord.hspec=  0.0;
    
    ////////////
    

    ScratchTestRecord.opt_flag= 255;
    ScratchTestRecord.opt_flag_exists = true;

    memset(ScratchPTR.test_text,0, MAX_STRING_SZ*sizeof(char));

    byte_read = readMpr( &ScratchTestRecord, record_length );
    if(GetPmrDebug()) printf("Bytecount = %i\n", byte_read);

    if(byte_read != record_length)
    {
        printf("PTR byte count mismatch. 1\n");
        return(FILE_READ_ERROR);
    }

    //Break the MPR down to multiple PTR's and call insert_ptr.
    memset(&ScratchPTR, 0, sizeof(ScratchPTR));
    ScratchPTR.test_num = ScratchTestRecord.test_num;
    ScratchPTR.head_num = ScratchTestRecord.head_num;
    ScratchPTR.site_num = ScratchTestRecord.site_num;
    ScratchPTR.test_flag = ScratchTestRecord.test_flag;
    ScratchPTR.parm_flag = ScratchTestRecord.parm_flag;
    
		if(global_mpr_tnum_tname_map.count(ScratchTestRecord.test_num)== 0)   ///I WANT TO REMOVE THIS!
		{
			//printf("Adding test name to global mpr storage of stuff.... %s  for test %i\n", ScratchTestRecord.test_text, ScratchTestRecord.test_num);
			global_mpr_tnum_tname_map[ScratchTestRecord.test_num] = (string)ScratchTestRecord.test_text;
			
			
			
		}

    
    
    memcpy(ScratchPTR.test_text, ScratchTestRecord.test_text, MAX_STRING_SZ*sizeof(char));
    memcpy(ScratchPTR.alarm_id, ScratchTestRecord.alarm_id, MAX_STRING_SZ*sizeof(char));

    //Deal with the Opt flag
    ScratchPTR.opt_flag = 253;

    if(ScratchTestRecord.opt_flag_exists)
    {
        ScratchPTR.opt_flag = ScratchTestRecord.opt_flag | 2;
    }

    ScratchPTR.results_scale = ScratchTestRecord.results_scale;
    ScratchPTR.llim_scale = ScratchTestRecord.llim_scale;
    ScratchPTR.ulim_scale = ScratchTestRecord.ulim_scale;
    ScratchPTR.llim = ScratchTestRecord.llim;
    ScratchPTR.ulim = ScratchTestRecord.ulim;

    memcpy(ScratchPTR.unitz, ScratchTestRecord.unitz, MAX_STRING_SZ*sizeof(char));
    memcpy(ScratchPTR.rfmt, ScratchTestRecord.rfmt, MAX_STRING_SZ*sizeof(char));
    memcpy(ScratchPTR.lfmt, ScratchTestRecord.lfmt, MAX_STRING_SZ*sizeof(char));
    memcpy(ScratchPTR.ufmt, ScratchTestRecord.ufmt, MAX_STRING_SZ*sizeof(char));

    ScratchPTR.lspec = ScratchTestRecord.lspec;
    ScratchPTR.hspec = ScratchTestRecord.hspec;
    
    
    	//Oct 18, 2011   ----I WANT TO REMOVE THIS!
			if(ScratchTestRecord.test_text[0] == '\0')
			{
				
				if(global_mpr_tnum_tname_map.count(ScratchTestRecord.test_num))
				{
					//If we can fit it, do it. Otherwise just leave it null....
					if(global_mpr_tnum_tname_map[ScratchTestRecord.test_num].size() < MAX_STRING_SZ)
					{
						memcpy(ScratchTestRecord.test_text, global_mpr_tnum_tname_map[ScratchTestRecord.test_num].c_str(), global_mpr_tnum_tname_map[ScratchTestRecord.test_num].size()*sizeof(char));
						ScratchTestRecord.test_text[global_mpr_tnum_tname_map[ScratchTestRecord.test_num].size()] = '\0';
					}
				}

				
				
			}
    
    

    unsigned short loop_idx;
    string pinname;
    unsigned string_sz;
    unsigned tname_sz, total_sz;

    if(ScratchTestRecord.rslt_cnt == ScratchTestRecord.rtn_icnt)//We have a multi-pin measure
    {
		
		//See if we have PMR indexes stored as default
		if(global_tnum_pmr_index_map.count(ScratchTestRecord.test_num) == 0)
		{
			//Add the PMR index values to global for this particular test number
			global_tnum_pmr_index_map[ScratchTestRecord.test_num] = ScratchTestRecord.rtn_indx;	
		}
		
        for(loop_idx = 0; loop_idx<ScratchTestRecord.rslt_cnt; loop_idx++)
        {
            ScratchPTR.test_result = ScratchTestRecord.rtn_rslt[loop_idx];

		
	
			memcpy(ScratchPTR.test_text, ScratchTestRecord.test_text, MAX_STRING_SZ*sizeof(char));
			

            //Append the pin name only if we are not merging duplicates
            //When not merging duplicate test numbers we assume that the user
            //wants to see all the results across all pins for that test and doesnt care about the actual pin.
            if(!GetMergeDupes())
            {
                pinname = "";
                if(ScratchTestRecord.rtn_indx.size() > loop_idx)
                {
                    if(pinmap_idx_to_name.count(ScratchTestRecord.rtn_indx[loop_idx]))
                        pinname = pinmap_idx_to_name[ScratchTestRecord.rtn_indx[loop_idx]];
                }
                else
                {
					
					//Ok, so for some reason we have fewer pin index values than test results. 
					//Lets just use the default for this test number...if we have it
					if(global_tnum_pmr_index_map.count(ScratchTestRecord.test_num))
					{
						
							if(global_tnum_pmr_index_map[ScratchTestRecord.test_num].size()>loop_idx)
							{
								 if(pinmap_idx_to_name.count(global_tnum_pmr_index_map[ScratchTestRecord.test_num][loop_idx]))
									pinname = pinmap_idx_to_name[global_tnum_pmr_index_map[ScratchTestRecord.test_num][loop_idx]];
								
								
							}else
							{
								printf("MPR pin name error -- Num Global PMR indexes too small !\n");
								
							}
						
						
					}
					else
					{
						
						printf("MPR pin name error -- Missing Global PMR indexes!\n");
						
					}
					
		    
                }
                string_sz = pinname.size();
                tname_sz = strlen(ScratchPTR.test_text);
                total_sz = string_sz + tname_sz + 2;  // + 2 for "/" and strncat null terminator
                if (total_sz > MAX_STRING_SZ)
                {
                    int temp = MAX_STRING_SZ - 2 - tname_sz;
                    if (temp < 0)
                        string_sz = 0;
                    else
                        string_sz = temp;
                }

                strcat(ScratchPTR.test_text, "/");
                strncat(ScratchPTR.test_text, pinname.c_str(), string_sz);
            }

            if(GetPmrDebug()) {
                printf("PIN DATA!\n");
                printf("	>>Test Number = %u\n", ScratchPTR.test_num);
                printf("	>>Head Number = %u\n", 	ScratchPTR.head_num);
                printf("	>>Site Number = %u\n", 	ScratchPTR.site_num);
                printf("	>>Test flag = %u\n", 	ScratchPTR.test_flag);
                printf("	>>Parm flag = %u\n", 	ScratchPTR.parm_flag);
                printf("	>>Test Result = %f\n", 	ScratchPTR.test_result);
                printf("	>>Test Text = %s\n", 	ScratchPTR.test_text);
                printf("	>>Alarm ID  = %s\n", 	ScratchPTR.alarm_id);
                printf("	>>Opt flag = %u\n", 	ScratchPTR.opt_flag);
                printf("	>>Results Scale = %i\n",ScratchPTR.results_scale);
                printf("	>>LLIM Scale = %i\n", 	ScratchPTR.llim_scale);
                printf("	>>ULIM Scale = %i\n", 	ScratchPTR.ulim_scale);
                printf("	>>LLIM  = %f\n", 	ScratchPTR.llim );
                printf("	>>ULIM  = %f\n", 	ScratchPTR.ulim );
                printf("	>>UNits = %s\n", 	ScratchPTR.unitz);
                printf("	>>Results Format  = %s\n", ScratchPTR.rfmt);
                printf("	>>LLIM Format     = %s\n", ScratchPTR.lfmt);
                printf("	>>ULIM Format     = %s\n", ScratchPTR.ufmt);
                printf("	>>Low Spec  = %f\n", 	ScratchPTR.lspec);
                printf("	>>Hi Spec   = %f\n\n", 	ScratchPTR.hspec);
            }


            sts = insertPtr(ScratchPTR);
            if(sts !=STS_OK)
            {
                printf("Error adding PTR to database!\n");
                return(DATA_ENTRY_ERROR);

            }
        }
    } else	//we have some shmoo data
    {
        char temp_text[MAX_STRING_SZ];
        unsigned temp_size;
        for(loop_idx = 0; loop_idx<ScratchTestRecord.rslt_cnt; loop_idx++)
        {
            ScratchPTR.test_result = ScratchTestRecord.rtn_rslt[loop_idx];
            //Append the shmoo input value
            memcpy(ScratchPTR.test_text, ScratchTestRecord.test_text, MAX_STRING_SZ*sizeof(char));

            //See above. Not going to append the force value to the test name unless
            //the user wants to separate duplicate test numbers
            if(!GetMergeDupes())
            {
                tname_sz = strlen(ScratchPTR.test_text);	//This should always be less than MAX_STRING_SZ
                string_sz = MAX_STRING_SZ-2-tname_sz;	//going to give 4 spaces for the unit
                snprintf(temp_text, string_sz, "/%f - %s", ScratchTestRecord.start_in + (ScratchTestRecord.incr_in * (float)loop_idx), ScratchTestRecord.unitz_in);
                strncat(ScratchPTR.test_text, temp_text, MAX_STRING_SZ - strlen(ScratchPTR.test_text) - 1);
            }

            if(GetPmrDebug()) {
                printf("SHMOO\n");
                printf("	>>Test Number = %u\n", ScratchPTR.test_num);
                printf("	>>Head Number = %u\n", 	ScratchPTR.head_num);
                printf("	>>Site Number = %u\n", 	ScratchPTR.site_num);
                printf("	>>Test flag = %u\n", 	ScratchPTR.test_flag);
                printf("	>>Parm flag = %u\n", 	ScratchPTR.parm_flag);
                printf("	>>Test Result = %f\n", 	ScratchPTR.test_result);
                printf("	>>Test Text = %s\n", 	ScratchPTR.test_text);
                printf("	>>Alarm ID  = %s\n", 	ScratchPTR.alarm_id);
                printf("	>>Opt flag = %u\n", 	ScratchPTR.opt_flag);
                printf("	>>Results Scale = %i\n",ScratchPTR.results_scale);
                printf("	>>LLIM Scale = %i\n", 	ScratchPTR.llim_scale);
                printf("	>>ULIM Scale = %i\n", 	ScratchPTR.ulim_scale);
                printf("	>>LLIM  = %f\n", 	ScratchPTR.llim );
                printf("	>>ULIM  = %f\n", 	ScratchPTR.ulim );
                printf("	>>UNits = %s\n", 	ScratchPTR.unitz);
                printf("	>>Results Format  = %s\n", ScratchPTR.rfmt);
                printf("	>>LLIM Format     = %s\n", ScratchPTR.lfmt);
                printf("	>>ULIM Format     = %s\n", ScratchPTR.ufmt);
                printf("	>>Low Spec  = %f\n", 	ScratchPTR.lspec);
                printf("	>>Hi Spec   = %f\n\n", 	ScratchPTR.hspec);
            }

            //Looks just like a single PTR entry now.
            sts = insertPtr(ScratchPTR);
            if(sts !=STS_OK)
            {
                printf("Error adding PTR to database!\n");
                return(DATA_ENTRY_ERROR);
            }
        }
    }

    return(byte_read);
}

int xStdfFile::processPtr(const unsigned short record_length)
{
    int byte_read;
    int sts = STS_OK;

    ParametricTestRecord ScratchTestRecord;

    memset(&ScratchTestRecord, 0, sizeof(ScratchTestRecord));
    ScratchTestRecord.opt_flag = 253; //Set all bits but the reserved bit. If this reserved bit gets set then we know we have opt_flag data


    byte_read = readPtr( &ScratchTestRecord, record_length );
    if(GetStdfDebug()) printf("Bytecount = %i\n", byte_read);

    if(byte_read != record_length)
    {
        printf("PTR byte count mismatch. 2\n");
        return(FILE_READ_ERROR);
    }

    if(GetStdfDebug())
    {
        printf("	>>Test Number = %u\n", ScratchTestRecord.test_num);
        printf("	>>Head Number = %u\n", 	ScratchTestRecord.head_num);
        printf("	>>Site Number = %u\n", 	ScratchTestRecord.site_num);
        printf("	>>Test flag = %u\n", 	ScratchTestRecord.test_flag);
        printf("	>>Parm flag = %u\n", 	ScratchTestRecord.parm_flag);
        printf("	>>Test Result = %f\n", 	ScratchTestRecord.test_result);
        printf("	>>Test Text = %s\n", 	ScratchTestRecord.test_text);
        printf("	>>Alarm ID  = %s\n", 	ScratchTestRecord.alarm_id);
        printf("	>>Opt flag = %u\n", 	ScratchTestRecord.opt_flag);
        printf("	>>Results Scale = %i\n",ScratchTestRecord.results_scale);
        printf("	>>LLIM Scale = %i\n", 	ScratchTestRecord.llim_scale);
        printf("	>>ULIM Scale = %i\n", 	ScratchTestRecord.ulim_scale);
        printf("	>>LLIM  = %f\n", 	ScratchTestRecord.llim );
        printf("	>>ULIM  = %f\n", 	ScratchTestRecord.ulim );
        printf("	>>UNits = %s\n", 	ScratchTestRecord.unitz);
        printf("	>>Results Format  = %s\n", ScratchTestRecord.rfmt);
        printf("	>>LLIM Format     = %s\n", ScratchTestRecord.lfmt);
        printf("	>>ULIM Format     = %s\n", ScratchTestRecord.ufmt);
        printf("	>>Low Spec  = %f\n", 	ScratchTestRecord.lspec);
        printf("	>>Hi Spec   = %f\n", 	ScratchTestRecord.hspec);
    }


    //OK, now do something with this PTR data!
    sts = insertPtr(ScratchTestRecord);
    if(sts != STS_OK)
    {
        printf("Error adding PTR to database!\n");
        return(DATA_ENTRY_ERROR);
    }

    return(byte_read);
}


int xStdfFile::insertPtr(ParametricTestRecord ptr_data)
{
    int sts = STS_OK;
    unsigned int idx;
    xSite *TheSite = NULL;
    xTest *TheTest = NULL;
    xDefaultData *TheDefaultData = NULL;
    float saved_upper_limit;
    float saved_lower_limit;
    float saved_result;

    if(GetStdfDebug()) printf("*INSERTING PTR\n");

    //First check to see if the site exists already in the datbase, if not..add it, otherwise return an index for that particular site into the site vector
    idx = AddSite(ptr_data.site_num);

    if(GetStdfDebug()) printf("	*Site index is at %u\n" , idx);

    //Now see if the test exists for this site.
    //Get a pointer to the site
    TheSite = GetSiteRef(idx);

    saved_upper_limit = ptr_data.ulim;
    saved_lower_limit = ptr_data.llim;
    saved_result = ptr_data.test_result;


    //Handle "non-compliant" files, such as the ST custom datalogger
    //ST only writes the test name to the ptr for the first instance of a particular test number
    //This doesn't quite follow the stdf specification as I interpret it.
    //Therefore, to handle this special case the block of code below can be enabled.
    //This block checks to see if the test_text field is empty and if its empty
    //it searches the default data (which is stored on a tnum basis only) for a matching test number.
    //If a matching test number is found that has a valid test_text field, then this text is assigned
    //to this particular instance of the test.
    //I Think it is fairly safe to leave this enabled all of the time, but it may be a good idea
    //to put a checkbox in the preferences dialog just incase there is a situation I haven't considered.
    if(1)
    {

        if(strlen(ptr_data.test_text) == 0 )
        {
            TheDefaultData = GetGlobalDefaultData(ptr_data.test_num );
            if(TheDefaultData)
            {
                TheDefaultData->tname.copy (ptr_data.test_text, MAX_STRING_SZ);
                if (TheDefaultData->tname.size() < MAX_STRING_SZ)
                    ptr_data.test_text[TheDefaultData->tname.size()] = '\0';
                else
                    ptr_data.test_text[MAX_STRING_SZ-1] = '\0';
            }
            TheDefaultData = NULL;
        }
    }


    //Does the test already exist on this site?????
    TheTest = TheSite->GetTestByNumName(ptr_data.test_num, ptr_data.test_text, GetMergeDupes());

    if(TheTest == NULL)	//The test doesnt exist on this site
    {
        if(GetStdfDebug()) printf("Test Not found on this site! Going to add one...\n");

        //Check to see if this site exists in the index list
        //We need this index to preserve the order in which the tests were executed
        //so that after we sort by something like "mean" or "std" we can get back to the original order
        xTest NewTest(m_prefs);
        NewTest.index = GetGlobalTestIndex(ptr_data.test_num, ptr_data.test_text, GetMergeDupes());
        NewTest.optional_data_added = 0;
        NewTest.tnum = ptr_data.test_num;
        NewTest.failCount = 0;
        NewTest.units = "";
        NewTest.tname = ptr_data.test_text;
        NewTest.common_scale = 1;
        NewTest.decibel_flag = 0;
        NewTest.milli_decibel_flag = 0;
        NewTest.llimFlag = 1;
        NewTest.hlimFlag = 1;

        TheTest = TheSite->AddTest(NewTest);

        //Does the test exist in the global test list of defalt data?
        TheDefaultData = GetGlobalDefaultData(ptr_data.test_num );
        if(TheDefaultData == NULL)	//Default data doesn't exist
        {

            xDefaultData NewDefaultData;
            unsigned int default_index = 0;

            //Set all the default parameters here
            NewDefaultData.dataset = false;
            NewDefaultData.tnum    = ptr_data.test_num;
            NewDefaultData.tname   = ptr_data.test_text;

            GlobalDefaultData.push_back(NewDefaultData);
            default_index = GlobalDefaultData.size();
            default_index--;

            global_tnum_index_map.insert(pair<unsigned int, unsigned int>(NewDefaultData.tnum, default_index));

            TheDefaultData = &GlobalDefaultData[default_index];

        }
    }


    //Resolve any optional data in the record
    if(!TheTest->optional_data_added )
    {
        if(GetStdfDebug()) printf("	*Optional Data Has Not been added for this test yet :( \n");
        sts = optional_data_check(&ptr_data, TheTest, TheDefaultData);
        if(sts!=STS_OK)
        {

            return(FILE_READ_ERROR);
        }
    }


    //Now add the data to this test
    //IS THE RESULT VALID?????
    if(((ptr_data.test_flag & 63) == 0)&&((ptr_data.parm_flag & 7) == 0) )
    {

        ptr_data.test_result = scale_test_result(ptr_data.test_result, TheTest->common_scale);

        // Set +/-INF to NaN to avoid gnuplot errors
        if (isinf(ptr_data.test_result))
            ptr_data.test_result = NAN;

        /*
         *  Add the result
         *  We need to use the global run count, not the site run count, to keep the map aligned for the gui  RM
         */
        bool failFlag = TheTest->AddResult (ptr_data.test_result, GetStdfRunNumber(), ptr_data.site_num);

        if(failFlag && ptr_data.site_num != ALL_SITES_SITE_NUM)
            IncrementStdfRunNumberFailCount(GetStdfRunNumber());

        if(GetStdfDebug()) printf("	>>Test Runs %u \n\n\n", TheTest->GetRuns());
    } 
    else
    {
        if(GetStdfDebug()) printf("+++++++++++++++++++++++++++++++++TEST RESULT NOT VALID!!!!!!!!!!!\n\n");
    }

    //Add this to the ALL SITES site. Force the site_num to ALL_SITES_SITE_NUM and run it back through this engine
    if(ptr_data.site_num != ALL_SITES_SITE_NUM)
    {
        // Test found in new run
        ++m_stdf_record_count;
        
        ptr_data.site_num       = ALL_SITES_SITE_NUM;
        ptr_data.llim           = saved_lower_limit;
        ptr_data.ulim           = saved_upper_limit;
        ptr_data.results_scale  = TheTest->common_scale;
        ptr_data.ulim_scale     = TheTest->common_scale;
        ptr_data.llim_scale     = TheTest->common_scale;
        ptr_data.test_result    = saved_result;
        sts = insertPtr(ptr_data);      // Recursive call
    }

    return(sts);
}

xDefaultData* xStdfFile::GetGlobalDefaultData(const unsigned int &tnum )
{
    unsigned int tnumcount = 0;


    tnumcount = global_tnum_index_map.count(tnum);
    if(GetStdfDebug()) printf("There are %u tests with TNUM = %u in the global list\n", tnumcount, tnum);

    if(tnumcount)	//If the test exists we'll have at least one instance of the test number
    {
        if(GetStdfDebug()) printf("			-->Test Index = %u\n", global_tnum_index_map[tnum]);
        return(&GlobalDefaultData[global_tnum_index_map[tnum]]);
    }

    if(GetStdfDebug()) printf("			-->Test %u doesnt exist in the global list, returning NULL ptr\n", tnum);
    return(NULL);
}

int xStdfFile::optional_data_check(ParametricTestRecord *ScratchTestRecord, xTest *test_data, xDefaultData *global_data)
{
    bool	default_found = false;

    //First check if we need to add default data for this particular test number.
    //Per StdF the default data is located on the very first instance of a particular test number.
    default_found = global_data->dataset;
    if(!default_found)
    {
        if(GetStdfDebug()) printf("Default data not set, setting defaults\n");
        if((ScratchTestRecord->opt_flag & 2) == 2)	//Then we actually have a opt_flag field in the record and can use the dat as def
        {
            if(GetStdfDebug()) printf("		Adding Default, optfield exists\n");

            global_data->tnum = ScratchTestRecord->test_num;

            /* Now add all this here data */
            if(!(ScratchTestRecord->opt_flag & 1))
            {
                global_data->common_scale = ScratchTestRecord->results_scale;
            } else	//If we dont have a valid scale just use 0
            {
                global_data->common_scale =0;
            }

            /* lower limit */
            if((ScratchTestRecord->opt_flag & 80) > 0)	/*LLIM is invalid set to inf*/
            {
                global_data->llimFlag  = TRUE;
                global_data->llim 	   = -INFINITY;
            } else	/*LLIM is valid, use it*/
            {
                if ((ScratchTestRecord->llim == -FLT_MAX) || (ScratchTestRecord->llim == -INFINITY)) {
                    global_data->llimFlag  = TRUE;
                    global_data->llim 	   = -INFINITY;
                }
                else {
                    global_data->llimFlag  = FALSE;
                    global_data->llim 	   = ScratchTestRecord->llim;
                    global_data->llim = scale_test_result(global_data->llim, global_data->common_scale);
                }
            }

            /* upper limit */
            if ((ScratchTestRecord ->opt_flag & 160) > 0) /*HLIM is invalid, use default*/
            {
                global_data->hlimFlag  = TRUE;
                global_data->hlim 		= INFINITY;
            } else
            {
                if ((ScratchTestRecord->ulim == FLT_MAX) || (ScratchTestRecord->ulim == INFINITY))
                {
                    global_data->hlimFlag  = TRUE;
                    global_data->hlim		= INFINITY;
                }
                else
                {
                    global_data->hlimFlag  = FALSE;
                    global_data->hlim 		= ScratchTestRecord->ulim;
                    global_data->hlim = scale_test_result(global_data->hlim, global_data->common_scale);
                }
            }

            global_data->units = ScratchTestRecord->unitz;
            prepend_unit_prefix(&global_data->units,ScratchTestRecord->results_scale);
            global_data->tname = ScratchTestRecord->test_text;

            // Convert units to lowercase
            std::string unitsLower = global_data->units;
            std::transform(unitsLower.begin(), unitsLower.end(), unitsLower.begin(),
                [](unsigned char c){ return std::tolower(c); });

            //Check for dB units
            if (unitsLower.find("db") != std::string::npos)
                global_data->decibel_flag = true;

            if (unitsLower.find("mdb") != std::string::npos)
                global_data->milli_decibel_flag = true;
            
            global_data->dataset = true;
            default_found = true;
        }

    }//test_index now holds the default test index

    /*NOW ADD DATA TO THIS PARTICULAR TEST*/
    if((ScratchTestRecord->opt_flag & 2) == 2)	//We actually have a opt_flag field in the record
    {
        if(GetStdfDebug()) printf("Valid OPT Flag\n");
        if(!(ScratchTestRecord->opt_flag & 1))
        {
            if(GetStdfDebug()) printf("Result Scale is Valid\n");
            test_data->common_scale = ScratchTestRecord->results_scale;
        } else	//If we dont have a valid scale see if we have somehting stored in default, otherwise just use 0
        {
            if(default_found)
            {
                if(GetStdfDebug()) printf("USING DEFAULT COMMON SCALE\n");
                test_data->common_scale = global_data->common_scale;
            }
            else
                test_data->common_scale = 0;
        }

        /* Do the lower limit */
        if((ScratchTestRecord->opt_flag & 80) > 0)	/*LLIM is invalid, use default*/
        {
            if (default_found)	/*Use the default. If default doesnt exist, just rail it out at -INF*/
            {
                if(GetStdfDebug()) printf("USING DEFAULT LOW LIMIT\n");
                test_data->llimFlag 	= global_data->llimFlag;
                test_data->llim 	= global_data->llim;
            } else
            {
                test_data->llimFlag  = TRUE;
                test_data->llim 		= -INFINITY;
            }
        } else	/*LLIM is valid, use it*/
        {
            ScratchTestRecord->llim = scale_test_result(ScratchTestRecord->llim, test_data->common_scale);
            /* Check for lack of limits (LTXC style = MAX FLOAT or INFINITY) */
            if ((ScratchTestRecord->llim == -FLT_MAX) || (ScratchTestRecord->llim == -INFINITY)) {
                test_data->llimFlag  = TRUE;
                test_data->llim 		= -INFINITY;
            }
            else {
                test_data->llimFlag  = FALSE;
                test_data->llim 		= ScratchTestRecord->llim;
            }
        }

        /* Do the upper limit */
        if ((ScratchTestRecord ->opt_flag & 160) > 0) /*HLIM is invalid, use default*/
        {
            if (default_found)	/*Use the default. If default doesnt exist, just rail it out at INF*/
            {
                if(GetStdfDebug()) printf("USING DEFAULT HIGH LIMIT\n");
                test_data->hlimFlag 	= global_data->hlimFlag;
                test_data->hlim 	= global_data->hlim;
            } else
            {
                test_data->hlimFlag  = TRUE;
                test_data->hlim 		= INFINITY;
            }
        } else
        {
            ScratchTestRecord->ulim = scale_test_result(ScratchTestRecord->ulim, test_data->common_scale);
            if ((ScratchTestRecord->ulim == FLT_MAX) || (ScratchTestRecord->ulim == INFINITY)) {
                test_data->hlimFlag  = TRUE;
                test_data->hlim 		= INFINITY;
            }
            else {
                test_data->hlimFlag  = FALSE;
                test_data->hlim 		= ScratchTestRecord->ulim;
            }
        }

        if(ScratchTestRecord->unitz[0] == '\0')	/*if we dont have any units, use default*/
        {
            if(default_found)
            {
                if(GetStdfDebug()) printf("USING DEFAULT UNITS\n");
                //memcpy(test_data->units, global_data->units, MAX_STRING_SZ);
                test_data->units = global_data->units;
                test_data->decibel_flag = global_data->decibel_flag;
                test_data->milli_decibel_flag = global_data->milli_decibel_flag;
            } else
            {
                test_data->units = "";
                prepend_unit_prefix(&test_data->units,test_data->common_scale);
                test_data->decibel_flag = false;
                test_data->milli_decibel_flag = false;
            }
        } else
        {
            //	memcpy(test_data->units, ScratchTestRecord->unitz, MAX_STRING_SZ);
            test_data->units = ScratchTestRecord->unitz;
            prepend_unit_prefix(&test_data->units,test_data->common_scale);

            // Convert units to lowercase
            std::string unitsLower = test_data->units;
            std::transform(unitsLower.begin(), unitsLower.end(), unitsLower.begin(),
                [](unsigned char c){ return std::tolower(c); });

            //Check for dB units
            if (unitsLower.find("db") != std::string::npos)
                test_data->decibel_flag = true;

            if (unitsLower.find("mdb") != std::string::npos)
                test_data->milli_decibel_flag = true;
        }

        //This was for the ST custom datalogger, but I moved all of this to the top of insertPTR.
        if(ScratchTestRecord->test_text[0] == '\0')
        {
            //if(default_found)
            //{
            //	if(GetStdfDebug()) printf("USING DEFAULT TEST NAME\n");
            //	test_data->tname= global_data->tname;
            //}else
            test_data->tname[0] = '\0';
        } else
        {

            test_data->tname = ScratchTestRecord->test_text;

        }

        test_data->optional_data_added = 1;
    }
    else	//Use all default data
    {

        if(GetStdfDebug()) printf("Just using default data, valid opt fields are missing\n");
        if(default_found)
        {
            test_data->common_scale = global_data->common_scale;
            test_data->llimFlag 	= global_data->llimFlag;
            test_data->llim 	= global_data->llim;
            test_data->hlimFlag 	= global_data->hlimFlag;
            test_data->hlim 	= global_data->hlim;
            test_data->units =  global_data->units;
            test_data->decibel_flag = global_data->decibel_flag;
        } else
        {
            test_data->common_scale = 0;
            test_data->llimFlag  = TRUE;
            test_data->llim 		= -INFINITY;
            test_data->hlimFlag  = TRUE;
            test_data->hlim 		= INFINITY;
            test_data->decibel_flag = FALSE;
        }
        test_data->optional_data_added = 1;

    }

    return(0);/*all is well*/
}

/*Scales test data and limit data*/
float xStdfFile::scale_test_result(const float &result, const char &scale)
{
    return(result*pow(10.0, scale));
}

/*Adds prefix to unit based on scale value*/
void xStdfFile::prepend_unit_prefix(string *unit, const char &scale)
{
    switch (scale) {

    case 15:
        *unit = "f" + *unit;

        break;
    case 12:
        *unit = "p" + *unit;

        break;
    case 9:
        *unit = "n" + *unit;

        break;
    case 6:
        *unit = "u" + *unit;

        break;
    case 3:
        *unit = "m" + *unit;

        break;
    case 2:
        *unit = *unit;

        break;
    case -3:
        *unit = "K" + *unit;

        break;
    case -6:
        *unit = "M" + *unit;

        break;
    case -9:
        *unit = "G" + *unit;

        break;
    case -12:
        *unit = "T" + *unit;

        break;
    default:
//        *unit = *unit;
        break;
    }
}


/*
 * Reads data from the Part Information Record (PIR)
 * - Indicates the beginning of a run
 */
int xStdfFile::readPir(unsigned short record_length)
{
    int             byte_count = 0;
    //int             result;
    unsigned char   site;   

    FILE *file = stdf_file;

    // Head number
    if (byte_count+1 > record_length) return(byte_count);
    /*result =*/ fread(&m_pirHeadNum, 1, 1, file);
    ++byte_count;
    if(GetStdfDebug()) printf("PIR: Head num %u\n", m_pirHeadNum);

    // Site number
    if (byte_count+1 > record_length) return(byte_count);
    /*result =*/ fread(&site, 1, 1, file);
    ++byte_count;
    // Recalculate site to adjust for ESC (if necessary) 168304
    m_pirSiteNum = calculateSite(m_pirHeadNum, site);
    if(GetStdfDebug()) printf("PIR: Site num %u (adjusted) %u\n", site, m_pirSiteNum);    

    return(byte_count);
}


/*
 * Reads data from the Datalog Text Record (DTR)
 * - Used by legacy LTXC datalogging to indicate more than 256 sites
 * - We ignore a size mismatch here and just continue
 */
int xStdfFile::readDtr(unsigned short record_length)
{
    int             byte_count = 0;
    unsigned char   text_bytes = 0;
    char            temp_text [MAX_STRING_SZ];
    int             result;

    FILE *file = stdf_file;

    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;
    if(GetStdfDebug()) printf("DTR text bytes:    %u %u\n", text_bytes, record_length);

    if (text_bytes > 0)
    {
        if(byte_count + text_bytes > record_length) return(byte_count);
        result = fread(&temp_text, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count += text_bytes;
    temp_text[text_bytes] = '\0';
    if(GetStdfDebug()) printf("DTR text:    %s\n", temp_text);

    // Check for ESC flag (Extended Site Configuration)
    // This means that the head number will be used to decode
    // sites beyond 256
    // 'TYPE':'ESC'
    std::string checkForFlag(temp_text);
    if (checkForFlag.find("'TYPE':'ESC'") != std::string::npos)
    {
        m_extendedSites = true;
        if(GetStdfDebug()) printf("- Found ESC flag!!!  Using Extended Site Configuration mode (ESC)\n");
    }

    return(byte_count);
}


/*
 * Reads data from the Part Result Record (PRR)
 * - Indicates the end of a run
 */
int xStdfFile::readPrr(const unsigned short record_length)
{
    FILE           *file = stdf_file;
    int             byte_count = 0;
    unsigned char   text_bytes = 0;
    unsigned short  temp_u2;
    unsigned char   temp_u1;
    unsigned char   temp_site;
    unsigned int   temp_u4;
    char            temp_b1;
    char            temp_text [MAX_STRING_SZ];
    int             result;

    // Head number
    if (byte_count+1 > record_length) return(byte_count);
    result = fread(&temp_u1, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;
    if(GetStdfDebug()) printf("PRR: Head num:        %u\n", temp_u1);

    // Site number
    if (byte_count+1 > record_length) return(byte_count);
    result = fread(&temp_site, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;
    m_prrSiteNum = calculateSite(temp_u1, temp_site);  // 168304
    if(GetStdfDebug()) printf("PRR: Site num:        %u (adjusted) %u\n", temp_site, m_prrSiteNum);

    // Part flag
    if (byte_count+1 > record_length) return(byte_count);
    result = fread(&temp_b1, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;
    if(GetStdfDebug()) printf("PRR: Part flag:       %x\n", temp_b1);

    // Number of tests executed
    if(byte_count+2 > record_length)return(byte_count);
    result = fread(&temp_u2, 2, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count += 2;
    if(byteswap)temp_u2 = byteSwapperUshort(temp_u2);
    if(GetStdfDebug()) printf("PRR: Number of tests: %hu\n", temp_u2);

    // Hardware bin number
    if(byte_count+2 > record_length)return(byte_count);
    result = fread(&m_prrHWBin, 2, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count += 2;
    if(byteswap)m_prrHWBin = byteSwapperUshort(m_prrHWBin);
    if(GetStdfDebug()) printf("PRR: Hardware bin:    %hu\n", m_prrHWBin);

    // Software bin number
    if(byte_count+2 > record_length)return(byte_count);
    result = fread(&m_prrSWBin, 2, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count += 2;
    if(byteswap)m_prrSWBin = byteSwapperUshort(m_prrSWBin);
    if(GetStdfDebug()) printf("PRR: Software bin:    %hu\n", m_prrSWBin);

    // Wafer X coordinate
    if (byte_count+2 > record_length) return(byte_count);
    result = fread(&m_prrWaferX, 2, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count += 2;
    if(byteswap)m_prrWaferX = byteSwapperUshort(m_prrWaferX);
    if(GetStdfDebug()) printf("PRR: Wafer (X):       %hd\n", m_prrWaferX);

    // Wafer Y coordinate
    if (byte_count+2 > record_length) return(byte_count);
    result = fread(&m_prrWaferY, 2, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count += 2;
    if(byteswap)m_prrWaferY = byteSwapperUshort(m_prrWaferY);
    if(GetStdfDebug()) printf("PRR: Wafer (Y):       %hd\n", m_prrWaferY);

    // Test time (ms)
    if(byte_count+4 > record_length)return(byte_count);
    result = fread(&m_prrTestTime, 4, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=4;
    if(byteswap)m_prrTestTime = byteSwapperUlong(m_prrTestTime);
    if(GetStdfDebug()) printf("PRR: Test time (ms):  %u\n", m_prrTestTime);

    // Part ID
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&temp_text, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count += text_bytes;
    temp_text[text_bytes] = '\0';
    m_prrPartID = temp_text;
    if(GetStdfDebug()) printf("PRR: Part ID:         %s\n", m_prrPartID.c_str());

    // Part description
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&temp_text, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count += text_bytes;
    temp_text[text_bytes] = '\0';
    if(GetStdfDebug()) printf("PRR: Part descrip:    %s\n", temp_text);

    // Part repair information
    if (byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&temp_text, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count += text_bytes;
    temp_text[text_bytes] = '\0';
    if(GetStdfDebug()) printf("PRR: Part repair info: %s\n", temp_text);

    return(byte_count);
}


/*
 * Reads data from the Wafer Configuration Record (WCR)
 * - One per stdf file
 */
int xStdfFile::readWcr(unsigned short record_length)
{
    FILE           *file = stdf_file;
    int             byte_count = 0;
    unsigned char   text_bytes = 0;
    unsigned short  temp_u2;
    unsigned char   temp_u1;
    unsigned int   temp_u4;
    char            temp_b1;
    char            temp_text [MAX_STRING_SZ];
    float_t         temp_r4;
    short           temp_i2;
    int             result;

    // Wafer size
    if (byte_count+4 > record_length) return(byte_count);
    result = fread(&m_wcrWaferSize, 4, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count += 4;
    if(byteswap)m_wcrWaferSize = byteSwapperFloat(m_wcrWaferSize);
    if(GetStdfDebug()||GetWaferDebug()) printf("WCR: Wafer size:      %f\n", m_wcrWaferSize);

    // Die height
    if (byte_count+4 > record_length) return(byte_count);
    result = fread(&m_wcrWaferDieHeight, 4, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count += 4;
    if(byteswap)m_wcrWaferDieHeight = byteSwapperFloat(m_wcrWaferDieHeight);
    if(GetStdfDebug()||GetWaferDebug()) printf("WCR: Die height:      %f\n", m_wcrWaferDieHeight);

    // Die width
    if (byte_count+4 > record_length) return(byte_count);
    result = fread(&m_wcrWaferDieWidth, 4, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count += 4;
    if(byteswap)m_wcrWaferDieWidth = byteSwapperFloat(m_wcrWaferDieWidth);
    if(GetStdfDebug()||GetWaferDebug()) printf("WCR: Die width:       %f\n", m_wcrWaferDieWidth);

    // Wafer units
    if (byte_count+1 > record_length) return(byte_count);
    result = fread(&m_wcrWaferUnits, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;
    if(GetStdfDebug()||GetWaferDebug()) printf("WCR: Wafer units:     %u\n", m_wcrWaferUnits);

    // Wafer flat orientation
    if (byte_count+1 > record_length) return(byte_count);
    result = fread(&m_wcrWaferFlatOrientation, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;
    if(GetStdfDebug()||GetWaferDebug()) printf("WCR: Wafer flat:      %c\n", m_wcrWaferFlatOrientation);

    // Die center - X coordinate
    if (byte_count+2 > record_length) return(byte_count);
    result = fread(&m_wcrWaferCenterX, 2, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count += 2;
    if(byteswap)m_wcrWaferCenterX = byteSwapperUshort(m_wcrWaferCenterX);
    if(GetStdfDebug()||GetWaferDebug()) printf("WCR: Wafer center X:  %hd\n", m_wcrWaferCenterX);

    // Die center - Y coordinate
    if (byte_count+2 > record_length) return(byte_count);
    result = fread(&m_wcrWaferCenterY, 2, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count += 2;
    if(byteswap)m_wcrWaferCenterY = byteSwapperUshort(m_wcrWaferCenterY);
    if(GetStdfDebug()||GetWaferDebug()) printf("WCR: Wafer center Y:  %hd\n", m_wcrWaferCenterY);

    // Wafer positive X direction
    if (byte_count+1 > record_length) return(byte_count);
    result = fread(&m_wcrWaferPositiveXDir, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;
    if(GetStdfDebug()||GetWaferDebug()) printf("WCR: Wafer pos x:     %c\n", m_wcrWaferPositiveXDir);

    // Wafer positive Y direction
    if (byte_count+1 > record_length) return(byte_count);
    result = fread(&m_wcrWaferPositiveYDir, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;
    if(GetStdfDebug()||GetWaferDebug()) printf("WCR: Wafer pos y:     %c\n", m_wcrWaferPositiveYDir);

    return(byte_count);
}


/*
 * Reads data from the Wafer Result Record (WRR)
 * - One per wafer tested
 */
int xStdfFile::readWrr(unsigned short record_length)
{
    FILE           *file = stdf_file;
    int             byte_count = 0;
    unsigned char   text_bytes = 0;
    unsigned short  temp_u2;
    unsigned char   temp_u1;
    unsigned int   temp_u4;
    char            temp_b1;
    char            temp_text [MAX_STRING_SZ];
    time_t          temp_time;
    unsigned char   temp_site;
    unsigned int    site;
    int             result;

    // Head number
    if (byte_count+1 > record_length) return(byte_count);
    result = fread(&temp_u1, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;
    if(GetStdfDebug()||GetWaferDebug()) printf("WRR: Head num:        %u\n", temp_u1);

    // Site number
    if (byte_count+1 > record_length) return(byte_count);
    result = fread(&temp_site, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;
    site = calculateSite(temp_u1, temp_site);
    if(GetStdfDebug()||GetWaferDebug()) printf("WRR: Site num:        %u (adjusted) %u\n", temp_site, site);

    // Finish Time
    if(byte_count+4 > record_length)return(byte_count);
    result = fread(&temp_u4, 4, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=4;
    if(byteswap)temp_u4 = byteSwapperUlong(temp_u4);
    temp_time = (time_t)temp_u4;
    if(GetStdfDebug()||GetWaferDebug()) printf("WRR: Finish Time:     %s", ctime(&temp_time));

    // Part count
    if(byte_count+4 > record_length)return(byte_count);
    result = fread(&temp_u4, 4, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=4;
    if(byteswap)temp_u4 = byteSwapperUlong(temp_u4);
    if(GetStdfDebug()||GetWaferDebug()) printf("WRR: Part Count:      %u\n", temp_u4);

    // Retest count
    if(byte_count+4 > record_length)return(byte_count);
    result = fread(&temp_u4, 4, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=4;
    if(byteswap)temp_u4 = byteSwapperUlong(temp_u4);
    if(GetStdfDebug()||GetWaferDebug()) printf("WRR: Retest Count:    %u\n", temp_u4);

    // Abort count
    if(byte_count+4 > record_length)return(byte_count);
    result = fread(&temp_u4, 4, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=4;
    if(byteswap)temp_u4 = byteSwapperUlong(temp_u4);
    if(GetStdfDebug()||GetWaferDebug()) printf("WRR: Abort Count:     %u\n", temp_u4);

    // Good count
    if(byte_count+4 > record_length)return(byte_count);
    result = fread(&temp_u4, 4, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=4;
    if(byteswap)temp_u4 = byteSwapperUlong(temp_u4);
    if(GetStdfDebug()||GetWaferDebug()) printf("WRR: Good Count:      %u\n", temp_u4);

    // Functional count
    if(byte_count+4 > record_length)return(byte_count);
    result = fread(&temp_u4, 4, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=4;
    if(byteswap)temp_u4 = byteSwapperUlong(temp_u4);
    if(GetStdfDebug()||GetWaferDebug()) printf("WRR: Functional Count:%u\n", temp_u4);

    // Wafer ID
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&temp_text, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count += text_bytes;
    temp_text[text_bytes] = '\0';
    m_wrrWaferID = temp_text;
    if(GetStdfDebug()||GetWaferDebug()) printf("WRR: Wafer ID:        %s\n", m_wrrWaferID.c_str());

    // Fab wafer ID
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&temp_text, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count += text_bytes;
    temp_text[text_bytes] = '\0';
    m_wrrFabWaferID = temp_text;
    if(GetStdfDebug()||GetWaferDebug()) printf("WRR: Fab wafer ID:    %s\n", m_wrrFabWaferID.c_str());

    // Wafer Frame ID
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&temp_text, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count += text_bytes;
    temp_text[text_bytes] = '\0';
    if(GetStdfDebug()||GetWaferDebug()) printf("WRR: Wafer Frame ID:  %s\n", temp_text);

    // Wafer Mask ID
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&temp_text, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count += text_bytes;
    temp_text[text_bytes] = '\0';
    if(GetStdfDebug()||GetWaferDebug()) printf("WRR: Wafer Mask ID:   %s\n", temp_text);

    // Wafer description - user
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&temp_text, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count += text_bytes;
    temp_text[text_bytes] = '\0';
    if(GetStdfDebug()||GetWaferDebug()) printf("WRR: Description User:%s\n", temp_text);

    // Wafer description - exec
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&temp_text, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count += text_bytes;
    temp_text[text_bytes] = '\0';
    if(GetStdfDebug()||GetWaferDebug()) printf("WRR: Description Exec:%s\n", temp_text);

    return(byte_count);
}


/*Reads data from the PTR record*/
/* This routine assumes that the file pointer is at the very beginning of the
data portion of this record */
int xStdfFile::readPtr( ParametricTestRecord *data, unsigned short record_length)
{
    FILE *file = stdf_file;

    unsigned char 	text_bytes=0;
    unsigned char temp_val;
    int byte_count = 0;
    int result;

    //Test Number
    if(byte_count+4 > record_length)return(byte_count);
    result = fread(&data->test_num, 4, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=4;

    if(byteswap)data->test_num=byteSwapperUlong(data->test_num);

    //Head Number
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&data->head_num, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;

    //printf("Head Num = %i\n",data->head_num);

    //Site Number
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&temp_val, 1, 1,  file);
    data->site_num = calculateSite(data->head_num, temp_val);  // 168304
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;

    //printf("Site Num = %i\n",data->site_num);

    //test flag
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&data->test_flag, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;

    //parm flag
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&data->parm_flag, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;

    //Test result
    if(byte_count+4 > record_length)return(byte_count);
    result = fread(&data->test_result, 4, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=4;

    if(byteswap)data->test_result=byteSwapperFloat(data->test_result);

    //printf("Result = %f\n",data->test_result);

    /*Test Text*/
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&data->test_text, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    data->test_text[text_bytes] = '\0';



    if(byte_count == record_length)
    {
        return(byte_count);
    }


    /*Alarm ID*/
    text_bytes = 0;
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&data->alarm_id, text_bytes , 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=text_bytes;
    }
    data->alarm_id[text_bytes] = '\0';
    //printf("Alarm = %s\n",data->alarm_id);


//Everything is optional beyond this point

    //Option Flag
    if(byte_count+1<=record_length)
    {
        result = fread(&data->opt_flag, 1, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        ++byte_count;
    } else
    {
        return(byte_count);
    }




    //printf("opttttt = %i\n",data->opt_flag);

    if(byte_count +1 <= record_length)
    {
        result = fread(&data->results_scale, 1, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        ++byte_count;
        if((data->opt_flag & RES_SCALE_MASK) )	//RES Scale is in-valid
            data->results_scale = 0;
    } else
    {
        return(byte_count);
    }



    if(byte_count+1 <= record_length)
    {
        result = fread(&data->llim_scale, 1, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        ++byte_count;
        if(!LLIM_MASK )
            data->llim_scale = 0;

    } else
    {
        return(byte_count);
    }


    if(byte_count+1 <= record_length)
    {
        result = fread(&data->ulim_scale, 1, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        ++byte_count;
        if(!HLIM_MASK)
            data->ulim_scale = 0;

    } else
    {
        return(byte_count);

    }

    if(byte_count+4 <= record_length)
    {
        //lower limit
        result = fread(&data->llim, 4, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=4;
        if(byteswap)data->llim=byteSwapperFloat(data->llim);
        if(!(LLIM_MASK))
            data->llim = 0.0;

    } else
    {
        return(byte_count);

    }


    if(byte_count+4 <= record_length)
    {
        //lower limit
        result = fread(&data->ulim, 4, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=4;
        if(byteswap)data->ulim=byteSwapperFloat(data->ulim);
        if(!(HLIM_MASK))
            data->ulim = 0.0;

    } else
    {
        return(byte_count);

    }


    /*Units*/
    text_bytes = 0;
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&data->unitz, text_bytes , 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=text_bytes;
    }
    data->unitz[text_bytes] = '\0';
    //printf("units = %s\n",data->unitz);

    /*Results Format*/
    text_bytes = 0;
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&data->rfmt, text_bytes , 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=text_bytes;
    }
    data->rfmt[text_bytes] = '\0';
    //printf("rfmt = %s\n",data->rfmt);

    /*LLIM Format*/
    text_bytes = 0;
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (-1);
    ++byte_count;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&data->lfmt, text_bytes , 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=text_bytes;
    }
    data->lfmt[text_bytes] = '\0';
    //printf("lfmt = %s\n",data->lfmt);

    /*ULIM Format*/
    text_bytes = 0;
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&data->ufmt, text_bytes , 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=text_bytes;
    }
    data->ufmt[text_bytes] = '\0';
    //printf("ufmt = %s\n",data->ufmt);

    if(byte_count+4<=record_length)
    {
        result = fread(&data->lspec, 4, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=4;
        if(byteswap)data->lspec=byteSwapperFloat(data->lspec);
        if((data->opt_flag & LO_SPEC_MASK))
            data->lspec = 0.0;

    } else
    {
        return(byte_count);


    }


    if(byte_count+4<=record_length)
    {

        result = fread(&data->hspec, 4, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=4;
        if(byteswap)data->hspec=byteSwapperFloat(data->hspec);
        //printf("hspec = %f\n",data->hspec);
        if((data->opt_flag & HI_SPEC_MASK))
            data->hspec = 0.0;

    } else
    {
        return(byte_count);


    }


    return(byte_count);

}

int xStdfFile::readFar()
{
    size_t result;

    result = fread(&cpu_type, 1, 1,  stdf_file);
    if (result != 1)
    {
        //fclose(stdf_file);
        return (FILE_READ_ERROR);
    }

    if(GetStdfDebug()) printf("CPU Type %i\n", cpu_type);
    result = fread(&stdf_ver, 1, 1,  stdf_file);
    if (result != 1)
    {
        //fclose(stdf_file);
        return (FILE_READ_ERROR);
    }

    if(cpu_type == CPU_SUN)
    {
        if(GetStdfDebug()) printf("Cpu Type is SUN\n");
        if(GetStdfDebug()) printf("File is BigEndian\n");
        endian_file = BIG_ENDIAN_FLAG;

    } else if (cpu_type == CPU_x86)
    {
        if(GetStdfDebug()) printf("Cpu Type is x86\n");
        if(GetStdfDebug()) printf("File is LittleEndian\n");
        endian_file = LITTLE_ENDIAN_FLAG;
    } else
    {
        printf("Unsupported File Type\n");
        //fclose(stdf_file);
        return (FILE_READ_ERROR);
    }
    if(endian_file != endian_workstation)
    {
        byteswap=1;
        if(GetStdfDebug()) printf("Swapping Bytes!\n\n\n");
    }

    return(STS_OK);
}

/*Reads data from the MIR record*/
/* This routine assumes that the file pointer is at the very beginning of the
data portion of this record */
int xStdfFile::readMir(unsigned short record_length)
{
    unsigned char 	text_bytes=0;
    int byte_count = 0;
    int result;
    unsigned int temp_u4;
    unsigned char temp_u1;
    unsigned short temp_u2;
    char temp_c1[1];
    char char_buffer[MAX_STRING_SZ];
    time_t temp_time;
    struct tm tmp_;
    struct tm *tmp = &tmp_;

    FILE *file = stdf_file;

    //Setup Time
    if(byte_count+4 > record_length)return(byte_count);
    result = fread(&temp_u4, 4, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=4;
    if(byteswap)temp_u4=byteSwapperUlong(temp_u4);

    if(GetStdfDebug()) printf("Setup_time value %u\n", temp_u4);
    temp_time = (time_t)temp_u4;

    char acb[32];
    //sprintf(data->setup_time, "%s", asctime(gmtime_r(&temp_time, tmp)));
    //sprintf(setup_time.c_str(), "%s", asctime(gmtime_r(&temp_time, tmp)));
    setup_time = asctime_r(gmtime_r(&temp_time, tmp), acb);
    //data->setup_time[strlen(data->setup_time)-1]='\0';	// Remove new-line from ctime string
    setup_time.erase(setup_time.length()-1);
    char tb[32];
    if(GetStdfDebug()) printf("Test was setup on--> %s\n", ctime_r(&temp_time, tb));
    if (GetMirDebug())   printf("Setup_time: %s\n", setup_time.c_str());

    //Start Time
    if(byte_count+4 > record_length)return(byte_count);
    result = fread(&temp_u4, 4, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=4;
    if(byteswap)temp_u4=byteSwapperUlong(temp_u4);

    if(GetStdfDebug()) printf("Start_time %u\n", temp_u4);
    temp_time = (time_t)temp_u4;
//	sprintf(data->start_time, "%s", ctime(&temp_time));
    //sprintf(data->start_time, "%s", asctime(gmtime_r(&temp_time, tmp)));
    start_time = asctime_r(gmtime_r(&temp_time, tmp), acb);
    start_time.erase(start_time.length()-1);
    //data->start_time[strlen(data->start_time)-1]='\0';	// Remove new-line from ctime string
    if(GetStdfDebug()) printf("Test was started on--> %s\n", ctime_r(&temp_time, tb));
    if (GetMirDebug())   printf("Start_time: %s\n", start_time.c_str());

    //Station Number
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&temp_u1, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if(GetStdfDebug()) printf("Station_num %u\n", temp_u1);
    if (GetMirDebug())   printf("Station_num: %u\n", temp_u1);

    //Mode Code
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&temp_c1, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if(GetStdfDebug()) printf("Mode Code %s\n", temp_c1);
    if (GetMirDebug())   printf("Mode_code: %s\n", temp_c1); //SPR 161389

    //Retest Code
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&temp_c1, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if(GetStdfDebug()) printf("Retest Code %s\n", temp_c1);
    if (GetMirDebug())   printf("Retest_code: %s\n", temp_c1); //SPR 161389

    //Protection Code
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&temp_c1, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if(GetStdfDebug()) printf("Protection Code %s\n", temp_c1);
    if (GetMirDebug())   printf("Protection_code: %s\n", temp_c1);  //SPR 161389

    //Burn Time
    if(byte_count+2 > record_length)return(byte_count);
    result = fread(&temp_u2, 2, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=2;
    if(byteswap)temp_u2=byteSwapperUshort(temp_u2);
    if(GetStdfDebug()) printf("Burn Time %u\n", temp_u2);
    if (GetMirDebug())   printf("Burn_time: %u\n", temp_u2);

    //Command Code
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&temp_c1, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if(GetStdfDebug()) printf("Command Code %s\n", temp_c1);
    if (GetMirDebug())   printf("Command_code: %s\n", temp_c1); //SPR 161389

    //Lot ID
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    lot_id.assign( char_buffer);
    if (GetMirDebug())   printf("Lot_id: %s\n", char_buffer);

    //Part Type
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    part_type.assign(char_buffer);
    if (GetMirDebug())   printf("Part_type: %s\n", char_buffer);

    //Node Name
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    workstation_name.assign(char_buffer);
    if (GetMirDebug())   printf("Node_name: %s\n", char_buffer);

    //Tester Type
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    tester_type.assign(char_buffer);
    if (GetMirDebug())   printf("Tester_type: %s\n", char_buffer);

    //Job Name
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    prog_name.assign(char_buffer);
    if (GetMirDebug())   printf("Job_name: %s\n", char_buffer);

    //Job Rev Num
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("Job_rev: %s\n", char_buffer);

    //Sublot ID
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    sublot_id.assign(char_buffer);
    if (GetMirDebug())   printf("Sublot_id: %s\n", char_buffer);

    //Operator Name
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    operator_name.assign(char_buffer);
    if (GetMirDebug())   printf("Operator_name: %s\n", char_buffer);

    //EXEC TYPE
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    os_type.assign(char_buffer);
    if (GetMirDebug())   printf("Exec_type: %s\n", char_buffer);

    //Exec Ver
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    os_ver.assign(char_buffer);
    if (GetMirDebug())   printf("Exec_ver: %s\n", char_buffer);

    //Test Code
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("Test_code: %s\n", char_buffer);

    //Test Temp
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    test_temp.assign(char_buffer);
    if (GetMirDebug())   printf("Test_temp: %s\n", char_buffer);

    //User Text
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("User_text: %s\n", char_buffer);

    //Aux Data
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1) return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("Aux_file: %s\n", char_buffer);

    //Package Type
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1) return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1) return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("Package_type: %s\n", char_buffer);

    //Family ID
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1) return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("Family_id: %s\n", char_buffer);

    //Date Code
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1) return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1) return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("Date_code: %s\n", char_buffer);

    //Facility ID
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1) return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1) return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("Facility_id: %s\n", char_buffer);

    //Floor ID
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1) return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1) return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("Floor_id: %s\n", char_buffer);

    //Process ID
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1) return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1) return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("Process_id: %s\n", char_buffer);

    //Oper Freq
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("Operator_freq: %s\n", char_buffer);

    //Spec Name
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1) return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1) return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("Spec_name: %s\n", char_buffer);

    //Spec Version
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1) return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1) return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("Spec_ver: %s\n", char_buffer);

    //Test Flow ID
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1) return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("Flow_id: %s\n", char_buffer);

    //Test Setup ID
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1) return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1) return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("Setup_id: %s\n", char_buffer);

    //Design Revision
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1) return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1) return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("Design_rev: %s\n", char_buffer);

    //Eng Lot ID
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1) return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1) return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("Engineering_id: %s\n", char_buffer);

    //ROM Code
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1) return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("ROM_code: %s\n", char_buffer);

    //Tester Serial Number
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1) return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1) return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("Tester_serial: %s\n", char_buffer);

    //Supervisor Name
    if(byte_count+1 > record_length) return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1) return (FILE_READ_ERROR);
    byte_count+=1;
    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length) return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1) return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    if (GetMirDebug())   printf("Supervisor_id: %s\n", char_buffer);

    return(byte_count);
}

int xStdfFile::readPmr(unsigned short record_length, unsigned short &pinmap_idx, PinInfo *info)
{
    unsigned char 	text_bytes=0;
    int byte_count = 0;
    int result;
    unsigned char temp_u1;
    unsigned char temp_site;
    unsigned int  site;
    unsigned short temp_u2;
    char char_buffer[MAX_STRING_SZ];

    FILE *file = stdf_file;

    //Get the PMR index
    if(byte_count+2 > record_length)return(byte_count);
    result = fread(&temp_u2, 2, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=2;
    if(byteswap)temp_u2=byteSwapperUshort(temp_u2);
    pinmap_idx = temp_u2;
    if(GetPmrDebug()) printf("	PMR_INDEX %u\n", temp_u2);

    //Get the Channel Type
    if(byte_count+2 > record_length)return(byte_count);
    result = fread(&temp_u2, 2, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=2;
    if(byteswap)temp_u2=byteSwapperUshort(temp_u2);
    if(GetPmrDebug()) printf("	CHANNEL_TYPE %u\n", temp_u2);

    //Get the channel name
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    //channel_name.assign(char_buffer);
    info->channel_name.assign(char_buffer);
    if(GetPmrDebug()) printf("	CHANNEL_NAME %s\n", char_buffer);

    //Get the Physical name
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    //channel_name.assign(char_buffer);
    info->physical_name.assign(char_buffer);
    if(GetPmrDebug()) printf("	PHYSICAL_NAME %s\n", char_buffer);

    //Get the Logical name
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&char_buffer, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    char_buffer[text_bytes] = '\0';
    info->logical_name.assign(char_buffer);
    if(GetPmrDebug()) printf("	LOGICAL_NAME %s\n", char_buffer);

    //Head Number
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&temp_u1, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;
    if(GetPmrDebug()) printf("	HEAD_NUM %u\n", temp_u1);

    //Site Number
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&temp_site, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;
    site = calculateSite(temp_u1, temp_site);  // 168304
    if(GetPmrDebug()) printf("	SITE_NUM %u (adjusted) %u\n", temp_site, site);

    return (byte_count);
}

signed int xStdfFile::readMpr( MultiParametricTestRecord *data, const unsigned short record_length)
{
    FILE *file = stdf_file;
    unsigned short j, k;
    unsigned char 	text_bytes=0;
    unsigned char tmp_char;
    unsigned short tmp_u2;
    float tmp_float;
    signed int byte_count = 0;
    int result;

    //Test Number
    if(byte_count+4 > record_length)return(byte_count);
    result = fread(&data->test_num, 4, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=4;

    if(byteswap)data->test_num=byteSwapperUlong(data->test_num);
    if(GetMprDebug()) printf("Test Num = %u\n",data->test_num);
//printf("    Byte count %li\n", byte_count);

    //Head Number
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&data->head_num, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;

    if(GetMprDebug()) printf("Head Num = %i\n",data->head_num);
//printf("    Byte count %li\n", byte_count);

    //Site Number
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&tmp_char, 1, 1,  file);
    data->site_num = calculateSite(data->head_num, tmp_char);  // 168304
    if (result != 1)return (FILE_READ_ERROR);
    ++byte_count;
    if(GetMprDebug()) printf("Site Num = %u (adjusted) %u\n", tmp_char, data->site_num);
//printf("    Byte count %li\n", byte_count);

    //test flag
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&data->test_flag, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;

    //parm flag
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&data->parm_flag, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;

    //RTN_ICNT
    if(byte_count+2 > record_length)return(byte_count);
    result = fread(&data->rtn_icnt, 2, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=2;
    if(byteswap)data->rtn_icnt=byteSwapperUshort(data->rtn_icnt);
    if(GetMprDebug()) printf("Rtn ICNT %u\n", data->rtn_icnt);
//printf("    Byte count %li\n", byte_count);

    //RSLT_CNT
    if(byte_count+2 > record_length)return(byte_count);
    result = fread(&data->rslt_cnt, 2, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=2;
    if(byteswap)data->rslt_cnt=byteSwapperUshort(data->rslt_cnt);

    if(GetMprDebug()) printf("Rslt CNT %u\n", data->rslt_cnt);
//printf("    Byte count %li\n", byte_count);

    //RTN_STAT array
    for(j=0; j<data->rtn_icnt; j+=2)
    {
        if(byte_count+1 > record_length)return(byte_count);
        result = fread(&tmp_char, 1, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=1;
        if(GetMprDebug()) printf("		Stat %i\n", tmp_char);
        data->rtn_stat.push_back(tmp_char);
    }
//	printf("    Byte count %li\n", byte_count);

    //RTN_RSLT
    for(k=0; k<data->rslt_cnt; k++)
    {
        if(byte_count+4 > record_length)return(byte_count);
        result = fread(&tmp_float, 4, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=4;

        if(byteswap)tmp_float=byteSwapperFloat(tmp_float);
        if(GetMprDebug()) printf("	Data %f\n", tmp_float);
        data->rtn_rslt.push_back(tmp_float);
    }

    //Test Text
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&data->test_text, text_bytes, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
    }
    byte_count+=text_bytes;
    data->test_text[text_bytes] = '\0';

    if(GetMprDebug()) printf("Text = %s\n", data->test_text);

    if(byte_count == record_length)
    {
        return(byte_count);
    }

    /*Alarm ID*/
    text_bytes = 0;
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&data->alarm_id, text_bytes , 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=text_bytes;
    }
    data->alarm_id[text_bytes] = '\0';

    if(GetMprDebug()) printf("Alarm Id = %s\n", data->alarm_id);

//Everything is optional below this point

    //Option Flag
    if(byte_count+1<=record_length)
    {
        result = fread(&data->opt_flag, 1, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=1;
        data->opt_flag_exists = true;
    } else
    {
        data->opt_flag_exists = false;
        return(byte_count);
    }

    if(GetMprDebug()) printf("Opt Flag = %u\n", data->opt_flag);

    if(byte_count +1 <= record_length)
    {
        result = fread(&data->results_scale, 1, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count++;
        if((data->opt_flag & RES_SCALE_MASK) )	//RES Scale is in-valid
            data->results_scale = 0;
    } else
    {
        return(byte_count);
    }

    if(GetMprDebug()) printf("Res Scale = %u\n", data->results_scale);

    if(byte_count+1 <= record_length)
    {
        result = fread(&data->llim_scale, 1, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count++;
        if(!LLIM_MASK )
            data->llim_scale = 0;

    } else
    {
        return(byte_count);
    }

    if(GetMprDebug()) printf("LLIM Scale =%u \n", data->llim_scale);


    if(byte_count+1 <= record_length)
    {
        result = fread(&data->ulim_scale, 1, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=1;
        if(!HLIM_MASK)
            data->ulim_scale = 0;

    } else
    {
        return(byte_count);

    }
    if(GetMprDebug()) printf("Hlim Scale =%u \n", data->ulim_scale);

    if(byte_count+4 <= record_length)
    {
        //lower limit
        result = fread(&data->llim, 4, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=4;
        if(byteswap)data->llim=byteSwapperFloat(data->llim);
        if(!(LLIM_MASK))
            data->llim = 0.0;

    } else
    {
        return(byte_count);

    }
    if(GetMprDebug()) printf("LLIM = %f\n", data->llim);

    if(byte_count+4 <= record_length)
    {
        //lower limit
        result = fread(&data->ulim, 4, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=4;
        if(byteswap)data->ulim=byteSwapperFloat(data->ulim);
        if(!(HLIM_MASK))
            data->ulim = 0.0;

    } else
    {
        return(byte_count);

    }

    if(GetMprDebug()) printf("HLIM = %f\n", data->ulim);

    //Start IN
    if(byte_count+4 <= record_length)
    {
        //lower limit
        result = fread(&data->start_in, 4, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=4;
        if(byteswap)data->start_in=byteSwapperFloat(data->start_in);
        if((data->opt_flag & IN_MASK) )	//Start In and Inc In are invalid
            data->start_in = 0.0;
    } else
    {
        return(byte_count);
    }

    if(GetMprDebug()) printf("Start in = %f\n", data->start_in);

    //Incr in
    if(byte_count+4 <= record_length)
    {
        //lower limit
        result = fread(&data->incr_in, 4, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=4;
        if(byteswap)data->incr_in=byteSwapperFloat(data->incr_in);
        if((data->opt_flag & IN_MASK) )	//Start In and Inc In are invalid
            data->incr_in = 0.0;

    } else
    {
        return(byte_count);

    }

    if(GetMprDebug()) printf("incr in = %f\n", data->incr_in);

    //RTN_idx
    if(GetMprDebug()) printf("RTM_ICNT = %u\n", data->rtn_icnt);
    for(j=0; j<data->rtn_icnt; j++)
    {
        if(byte_count+2 <= record_length)
        {
            if(byte_count+2 > record_length)return(byte_count);
            result = fread(&tmp_u2, 2, 1,  file);
            if (result != 1)return (FILE_READ_ERROR);
            byte_count+=2;

            if(byteswap)tmp_u2=byteSwapperUshort(tmp_u2);

            data->rtn_indx.push_back(tmp_u2);

            if(GetMprDebug()) printf("	PMR IDX = %u\n", tmp_u2);

        } else
        {
            return(byte_count);
        }
    }

    /*Units*/
    text_bytes = 0;
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&data->unitz, text_bytes , 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=text_bytes;
    }
    data->unitz[text_bytes] = '\0';
    if(GetMprDebug()) printf("units = %s\n",data->unitz);

    // Units In
    text_bytes = 0;
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&data->unitz_in, text_bytes , 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=text_bytes;
    }
    data->unitz_in[text_bytes] = '\0';
    if(GetMprDebug()) printf("units_in = %s\n",data->unitz_in);

    /*Results Format*/
    text_bytes = 0;
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (FILE_READ_ERROR);
    byte_count+=1;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&data->rfmt, text_bytes , 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=text_bytes;
    }
    data->rfmt[text_bytes] = '\0';
    if(GetMprDebug()) printf("rfmt = %s\n",data->rfmt);

    /*LLIM Format*/
    text_bytes = 0;
    if(byte_count+1 > record_length)return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)return (-1);
    byte_count+=1;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&data->lfmt, text_bytes , 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=text_bytes;
    }
    data->lfmt[text_bytes] = '\0';
    if(GetMprDebug()) printf("lfmt = %s\n",data->lfmt);

    /*ULIM Format*/
    text_bytes = 0;
    if(byte_count+1 > record_length)
        return(byte_count);
    result = fread(&text_bytes, 1, 1,  file);
    if (result != 1)
        return (FILE_READ_ERROR);
    byte_count+=1;

    if (text_bytes > 0)
    {
        if(byte_count+text_bytes > record_length)return(byte_count);
        result = fread(&data->ufmt, text_bytes , 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=text_bytes;
    }
    data->ufmt[text_bytes] = '\0';
    if(GetMprDebug()) printf("ufmt = %s\n",data->ufmt);

    if(byte_count+4<=record_length)
    {
        result = fread(&data->lspec, 4, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=4;
        if(byteswap)data->lspec=byteSwapperFloat(data->lspec);
        if((data->opt_flag & LO_SPEC_MASK))
            data->lspec = 0.0;

    } else
    {
        return(byte_count);
    }

    if(GetMprDebug()) printf("lspec = %f\n",data->lspec);
    if(byte_count+4<=record_length)
    {
        result = fread(&data->hspec, 4, 1,  file);
        if (result != 1)return (FILE_READ_ERROR);
        byte_count+=4;
        if(byteswap)data->hspec=byteSwapperFloat(data->hspec);

        if((data->opt_flag & HI_SPEC_MASK))
            data->hspec = 0.0;
    } else
    {
        return(byte_count);
    }
    if(GetMprDebug()) printf("hspec = %f\n",data->hspec);
    //printf("    Byte count %li\n", byte_count);
    return(byte_count);
}

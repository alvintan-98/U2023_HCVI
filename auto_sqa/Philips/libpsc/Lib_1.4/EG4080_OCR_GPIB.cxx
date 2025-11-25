
/*****************************************************************************************

  Module : EG4080_OCR_GPIB.cxx
  Purpose: ExternalInterface file EG4080_OCR_GPIB
  History:
     10-18-95  -JFA-  Changed Bins > 255 to bin as bin 255, instead of % 256.
     960909    -WMK-  Cloned from EG4080_OCR_GPIB EIM. Added MultiSite capability.
     990323    -CMI-  Rev2.0
                      Given a good clean up name changed to EG4080_OCR_GPIB.
     000815    -KHF-  Create the OCR function into this code V1.1
     080501    -AS -  Changes for R10.8

ToDo:
o   ErrorChecking: Does PCOF response (Dn) for SiteCount match LoadSites?
o   ErrorChecking: Error out if SiteCount is greater than LoadSites
o   Should this be just one 4080_GPIB driver with MS capability??
o   Colby Kirschenmann, EG AppsEngr  727-6500 x4023
o   Localize all variables in .hxx.



*****************************************************************************************/
#include <stdio.h>
#include <mtplib/ev_iostream.hxx>
#include <string.h>
#include <gpib.hxx>

#include "EG4080_OCR_GPIB.hxx"
#include "EG4080_OCR_GPIB.mid"

#include "PSCConfig.h"
#include "PSCCommon.ixx"		/* Common code; mainly debugging stuff */

const int MaxProbeSites = 16;
const int MaxProbeSitesPlusOne = MaxProbeSites + 1;

extern  boolean reset_occured;

char *EG4080_OCR_GPIB::get_string (char *message, int *mess_index)
{
    static char value_txt[10];
    int  value_index = 0;
    do
        if (message[*mess_index] == ' ')
            (*mess_index)++;                           // skip ' ' in message, don't add to value_txt
        else
            value_txt[value_index++] = message[(*mess_index)++];
    while (message[*mess_index] != '.');
    value_txt[value_index] = '\0';
    return value_txt;
}

int  EG4080_OCR_GPIB::get_value (char *message, int *mess_index)
{
    char value_txt[10];
    int  value_index = 0;
    do
        value_txt[value_index++] = message[(*mess_index)++];
    while (isdigit(message[*mess_index]));
    value_txt[value_index] = '\0';
    return atoi(value_txt);
}

void EG4080_OCR_GPIB::parse_out_ID (char *message)
{
    // fprintf(stdout, "The ID message is %s\n", message);
    // Format returned : ppppp.rr.nnnnnn-vvv    ie. 4080X.47.7276500-001
    // Stored in ProbID.mode/.sw_rev_level/.sw_part_no/.sw_ver_no
    int mess_index = 0;
    strcpy(ProbID.model, get_string(message, &mess_index));
    mess_index++;
    strcpy(ProbID.sw_rev_level, get_string(message, &mess_index));
    mess_index++;
    ProbID.sw_part_no = get_value(message, &mess_index);
    mess_index++;
    ProbID.sw_ver_no  = get_value(message, &mess_index);
}

void EG4080_OCR_GPIB::parse_out_PCOF (char *message)
{
    // fprintf(stdout, "The PCOF message is %s\n", message);
    // Response Format : DnXn1Yn1Xn2Yn2...Xn8Yn8
    // Stored in SiteCount, die_coordinate_offsets[1..SiteCount].Xcoord/.Ycoord 
    int dco_index = 1;
    int mess_index = 1;
    // printf(" Parse out PCOF message is %s\n",message);
    SiteCount = get_value(message, &mess_index);
    // printf("Site Count = %d\n",SiteCount);
    for (int die_offset_pairs = 1; die_offset_pairs <= SiteCount; die_offset_pairs++) {
        if (message[mess_index++] == 'X') {
            die_coordinate_offsets[dco_index].Xcoord = get_value(message, &mess_index);
        }
        if (message[mess_index++] == 'Y') {
            die_coordinate_offsets[dco_index].Ycoord = get_value(message, &mess_index);
        }
        dco_index++;
    }
    
    //create site arrays
    OccupiedSites = new int[SiteCount+1];
    selected_sites = new int[SiteCount+1];
    x_coords = new int[SiteCount+1];
    y_coords = new int[SiteCount+1];

    for(int site_num=0; site_num<=SiteCount; site_num++) {
      OccupiedSites[site_num] = 0;
      selected_sites[site_num] = 0;
      x_coords[site_num] = 0;
      y_coords[site_num] = 0;
    }
}

void EG4080_OCR_GPIB::parse_out_TS (char *message)
{
    // fprintf(stdout, "The TS message is %s\n", message);
    int mess_index = 2;
    if (message[mess_index++] == 'X') {
        ReferenceDie.Xcoord = get_value(message, &mess_index);
    }
    if (message[mess_index++] == 'Y') {
        ReferenceDie.Ycoord = get_value(message, &mess_index);
    }

    /* change by ken 000815 */
    OnWaferCode = 1; // set as default in case only single site testing.
    //printf ("Looking for comma to find On wafer code, Message[%d] = 0x%x\n",mess_index, message[mess_index]);
    if (message[mess_index++] == ',') { //found comma so get OnWaferCode
        OnWaferCode = get_value(message, &mess_index);
    // What if no comma ie. Multi-Die Probing disabled??
    }
}


//********************************************************************************************
// init_local_member_data()
//*********************************************************************************************
void EG4080_OCR_GPIB::init_local_member_data()
{
  
}
  


//*** EG4080_OCR_GPIB::ExtIntfInit ***********************************************************************************************//

void EG4080_OCR_GPIB::ExtIntfInit (ProgramControl *program, const int head) 
{
  if (TRACING) {
	sprintf(errbuf, "EG4080_OCR_GPIB::ExtIntfInit: Start: \n");
	printtrace(errbuf);
  }
    char listen_message[80];
    int mes_len;
    
  fprintf(stderr, "EG4080_OCR_GPIB ver 1.1 for R10 initializing.\n");
  gpib_port = new eVt_gpib(eV_gpib_ph_bus, head, head, this); // Create the GPIB object (declared in EG4080_OCR_GPIB.hxx)

  if (!gpib_port->initialize())
    cerr << "Error in initializing GPIB controller for EG4080 prober." << endl;
  gpib_port->remote_enable();


  // printf("\n\tStarting EG4080 Combination GPIB Driver !!\n);
  num_loaded_sites = program->getNumberOfLoadedSites();
  loaded_sites = program->getLoadedSites();
  clearSummary = TRUE;
  
  gpib_port->talk("SM15M0000100101010"); // Make sure MC/MF "REST OF COMMANDS" is OFF
  gpib_port->talk("WM1");                // Enable XY die coordinate reporting w/ TS 

  // send the ?W command to the prober to get back wafer id.  by ken 000815 
  gpib_port->talk("?W");     // send the command to the prober
  gpib_port->listen(listen_message, mes_len);  // get the info of wafer id

  if (TRACING) {
     sprintf(errbuf, "   EG4080_OCR_GPIB::ExtIntfInit: waferid:%s, length:%d \n",listen_message, mes_len);
     printtrace(errbuf);
  }
         
  // write the wafer id to OCR_FILENAME  by ken 000815   
  FILE 	 *fp;
  char 	 OCR_filename[_POSIX_PATH_MAX];

  strcpy(OCR_filename,"/tmp/OCR_FILENAME");
  if ((fp = fopen(OCR_filename,"w")) == NULL) { 
 	 sprintf(errbuf, "EG4080_OCR_GPIB::ExtIntfInit::Can't open %s \n",OCR_filename);
  }
  fprintf(fp, "%s\n", listen_message);
  fclose(fp);
	  
  // **** Download file <Test file name>.eg4080 (removing existing extension) to the prober, if it exists
  // Determine the filename
  char filename[1024];
  const char *nameptr = program->getProgramPath();
  if((nameptr != NULL) && (nameptr[0] != '\0'))
    {// If no program name then don't look for file with .eg4080 extension
      strcpy(filename, nameptr);
      for (int name_ptr = strlen(filename); name_ptr >= 0; name_ptr--) // look for the '.' extension
        if (filename[name_ptr] == '.') {              // found the '.'
          filename[name_ptr] = '\0';                // change to null
          break;
        }
      strcat(filename, ".eg4080");                      // add on the .eg4080 extension

      FILE* download_file;
      download_file = fopen(filename, "r");
      if (download_file != NULL) {                      // the file exists
        char gpib_data[256];
        gpib_port->configure_for_talk();              // the components of talk are used for throughput reasons

        while (fgets(gpib_data, sizeof(gpib_data), download_file) != NULL) { // got a line from the file
          if (gpib_data[0] != '#') {                // line is not a comment, send it to prober
            int nl_position = strlen(gpib_data) - 1;      // find position of \n
            gpib_data[nl_position] = '\0';                // convert the \n to \0
            if (strlen(gpib_data) > 0)                    // not an empty line
              gpib_port->send_data(gpib_data);          // send it to the prober
          }
        }

        gpib_port->untalk_unlisten();
        fclose(download_file);
      }
    }


  // Query for ProberID and S/W Revision
  /* 960924 - Per EG, all EG4080 customers have at least software revision
     //          4.63. This means that all current EG4080s will understand the
     //          PCOF query, hence no ID query is necessary. 
     gpib_port->talk("ID");                   
     gpib_port->listen(listen_message, mes_len);       // Format returned : ppppp.rr.nnnnnn-vvv
     parse_out_ID(listen_message);                     // Stored in ProbID.mode/.sw_rev_level/.sw_part_no/.sw_ver_no
  */
    
  //set srq_enable
  gpib_port->srq_enable();

  // Query for Max Testable Sites
  PCOF_Flag = TRUE;
  gpib_port->talk("$?PCOF");                   


  /*** That's it ! -------------------------------------------------------*/

  if (TRACING) {
	sprintf(errbuf, "EG4080_OCR_GPIB::ExtIntfInit: Finished.\n");
	printtrace(errbuf);
  }
  
  

} // EG4080_OCR_GPIB::ExtIntfInit


//*** EG4080_OCR_GPIB::ExtIntfInput **********************************************************************************************//

// changed by AS for R10.8 080501
//void EG4080_OCR_GPIB::ExtIntfInput (ProgramControl *program, int head, int hwid, int event)
void EG4080_OCR_GPIB::ExtIntfInput (ProgramControl *program, int , int , int )
{

  if (TRACING) {
	sprintf(errbuf, "EG4080_OCR_GPIB::ExtIntfInput: Start: \n");
	printtrace(errbuf);
  }
    char listen_message[80],listen_message1[80];
    int mes_len;  

  char sp_status;
  if (gpib_port->serial_poll(sp_status)) {           // prober needs service

    gpib_port->listen(listen_message, mes_len);
    if (PCOF_Flag) {
      parse_out_PCOF(listen_message);            // Response Format : DnXn1Yn1Xn2Yn2...Xn8Yn8
      PCOF_Flag = FALSE;                         // Stored in SiteCount, die_coordinate_offsets[1..SiteCount].Xcoord/.Ycoord
    }

    else if (listen_message[0] == 'T') {           // looking for TS/TA/TR/TF test start message
      char second_character = listen_message[1];
      if ((second_character == 'S') || (second_character == 'A') ||
          (second_character == 'R') || (second_character == 'F')) {  // found TS/TA/TR/TF test start message

        if (second_character == 'F') {         // TF - Test First Die message (start of wafer)

	     // send the ?W command to the prober to get back wafer id.  by ken 000815 
	      gpib_port->talk("?W");     // send the command to the prober
              gpib_port->listen(listen_message1, mes_len);  // get the info of wafer id
              
          gpib_port->talk("WM1");            // Enable XY die coordinate reporting w/ TS (done again in case prober lost power)

	  if (TRACING) {
  	    sprintf(errbuf, "   EG4080_OCR_GPIB::ExtIntfInput: waferid:%s, length:%d \n",listen_message1, mes_len);
            printtrace(errbuf);
          }
 
          if(program->setStartOfWafer() != EVXA::OK)
            fprintf(stderr, "Error Eg4080_GPIB setStartOfWafer\n");
         
            // write the wafer id to OCR_FILENAME  by ken 000815   
             FILE  	*fp;
             char		OCR_filename[_POSIX_PATH_MAX];

	     strcpy(OCR_filename,"/tmp/OCR_FILENAME");
	     if ((fp = fopen(OCR_filename,"w")) == NULL) { 
	        sprintf(errbuf, "EG4080_OCR_GPIB::ExtIntfInput::Can't open %s \n",OCR_filename);
	     }
	     fprintf(fp, "%s\n", listen_message1);
	     fclose(fp);           
        }

        ReferenceDie.Xcoord = 0; // parse_out_TS sets ReferenceDie
        ReferenceDie.Ycoord = 0;

        // Determine the XY coordinates and on-wafer code from TS/TA/TR/TF message. TSXnYn,n
        parse_out_TS(listen_message);          // Stored in ReferenceDie.Xcoord/.Ycoord, OnWaferCode

        // Based on OnWaferCode value, update OccupiedSites array for this TS
        // printf("SiteCount = %d, OnWaferCode =%d\n",SiteCount,OnWaferCode);
        for (int site = 1; site <= SiteCount; site++) {
          OccupiedSites[site] = ((OnWaferCode & (0x01<<(site-1))) != 0) ? 1:0;
        }
        /*
          | |   | |   | |   | |   LoadedSites    - from TestProgram

          | |   | |   | |   | |   OccupiedSites  - from TS,n command. What the prober thinks it is about to test
                
          | |   | |   | |   | |   SelectedSites  - What the tester will test and have a Bin result for
          */
                
        // Determine which sites to be selected (Tested) based on loaded sites and Occupied sites (TS,n)
        for (int nsite = 1; nsite<=SiteCount; nsite++) {
          if (nsite > MaxProbeSites)          // make sure prober can support this site
            break;
          if ((nsite <= num_loaded_sites) && (OccupiedSites[nsite] == 1) && (loaded_sites[nsite] == 1)) {
            selected_sites[nsite] = 1;  // for every OccupiedSite and LoadedSite, add to selected_site

            // Create X/Y coordinate for the Occupied site
            x_coords[nsite] = ReferenceDie.Xcoord+die_coordinate_offsets[nsite].Xcoord;
            y_coords[nsite] = ReferenceDie.Ycoord+die_coordinate_offsets[nsite].Ycoord;
          }
          else {
            selected_sites[nsite] = 0;
            x_coords[nsite] = 0;
            y_coords[nsite] = 0;
          }
        }

        //set site information and wafer coords
        if(program->setWaferCoords(SiteCount+1, selected_sites, x_coords, y_coords) != EVXA::OK)
          fprintf(stderr, "Error EG4080_OCR_GPIB setWaferCoords\n");

        if ((second_character == 'A') || (second_character == 'R')) {
          // TA - Test Again After Pause or TR - Retest message
          if(program->restart(EVXA::NO_WAIT) != EVXA::OK)
            fprintf(stderr, "Error EG4080_OCR_GPIB restart\n");
        }
        else {
          // TS - Test Start or TF - Test First Die message
          if(program->start(EVXA::NO_WAIT) != EVXA::OK)
            fprintf(stderr, "Error EG4080_OCR_GPIB start\n");
        }
      }
    }

    else if (!strncmp(listen_message, "PA", 2)) {  // Pause/Continue message
      clearSummary = FALSE;
  
      if(program->reset() != EVXA::OK)
        fprintf(stderr, "Error EG4080_OCR_GPIB reset\n");
    }

    else if (!strncmp(listen_message, "PC", 2)) {  // Pattern Complete (end of wafer)
      gpib_port->talk("WM1");      // Enable XY die coordinate reporting w/ TS (done again in case prober lost power)
      if(program->setEndOfWafer() != EVXA::OK)
        fprintf(stderr, "Error EG4080_OCR_GPIB setEndOfWafer\n");
    }

    else if (!strncmp(listen_message, "CO", 2)) {  // Continue message
    }
  }

  gpib_port->srq_reinterrupt();                      // Cause new interrupt if more than one SRQ was active

  /*** That's it ! -------------------------------------------------------*/

  if (TRACING) {
	sprintf(errbuf, "EG4080_OCR_GPIB::ExtIntfInput: Finished.\n");
	printtrace(errbuf);
  }
  

} // EG4080_OCR_GPIB::ExtIntfInput



//*** EG4080_OCR_GPIB::ExtIntfExit ***********************************************************************************************//

// changed by AS for R10.8 080501
//void EG4080_OCR_GPIB::ExtIntfExit (ProgramControl *program, boolean last) 
void EG4080_OCR_GPIB::ExtIntfExit (ProgramControl *, boolean ) 
{


  if (TRACING) {
	sprintf(errbuf, "EG4080_OCR_GPIB::ExtIntfExit: Start: \n");
	printtrace(errbuf);
  }
  

  if (gpib_port != NULL)
    delete(gpib_port);

  if(OccupiedSites != NULL) {
    delete []OccupiedSites;
    OccupiedSites = NULL;
  }
  if(selected_sites != NULL) {
    delete []selected_sites;
    selected_sites = NULL;
  }
  if(x_coords != NULL) {
    delete []x_coords;
    x_coords = NULL;
  }
  if(y_coords != NULL) {
    delete []y_coords;
    y_coords = NULL;
  }


  /*** That's it ! -------------------------------------------------------*/

  if (TRACING) {
	sprintf(errbuf, "EG4080_OCR_GPIB::ExtIntfExit: Finished.\n");
	printtrace(errbuf);
  }
  


} // EG4080_OCR_GPIB::ExtIntfExit



//*** EG4080_OCR_GPIB::StartTest *************************************************************************************************//


// changed by AS for R10.8 080501
//void EG4080_OCR_GPIB::StartTest (ProgramControl *program, const char *text_msg)
void EG4080_OCR_GPIB::StartTest (ProgramControl *, const char *)
{


  if (TRACING) {
	sprintf(errbuf, "EG4080_OCR_GPIB::StartTest: Start: \n");
	printtrace(errbuf);
  }
  
  user_reset = FALSE;

  /*** That's it ! -------------------------------------------------------*/

  if (TRACING) {
	sprintf(errbuf, "EG4080_OCR_GPIB::StartTest: Finished.\n");
	printtrace(errbuf);
  }


} // EG4080_OCR_GPIB::StartTest


//############################################################################
//    EG4080_OCR_GPIB::EndOfTest
//############################################################################
// changed by AS for R10.8 080501
//void EG4080_OCR_GPIB::EndOfTest (ProgramControl *program,const int array_size,
//                             const int site[],const int serial[],const int hwbin[],
//                             const int swbin[],const int pass[]) 
void EG4080_OCR_GPIB::EndOfTest (ProgramControl *,const int array_size,
                             const int site[],const int [],const int hwbin[],
                             const int [],const int [])
{

  if (TRACING) {
	sprintf(errbuf, "EG4080_OCR_GPIB::EndOfTest: Start: \n");
	printtrace(errbuf);
  }
  

  if (user_reset)                                // Don't send Test complete if user does reset
    return;


  // if SiteCount and load_sites == 1?
  /*  Single site (from EG4080_OCR_GPIB)
      ev_SiteNumber site = nSitesIterator.Start();

      char bin_message[10];
      if (hard_bin[site] > 255)
      sprintf(bin_message, "TC255");              // EG4080 allows 256 bins
      else
      sprintf(bin_message, "TC%d", hard_bin[site]);
      gpib_port->talk(bin_message);
      */
    
  char bin_message[66];
  char HardBinStr[10];
  if (SiteCount == 1) {
    // Use TC command for Single Die Testing
    int site_num = 1;
    if (hwbin[site_num] > 255)
      sprintf(bin_message, "TC255"); // EG4080 allows 256 bins
    else
      sprintf(bin_message, "TC%d", hwbin[site_num]);
  }
  else {
    sprintf(bin_message, "ET");
    for (int nsite = 1; nsite < array_size; nsite++) {  // loop for every Site (PCOF response)
      if (nsite > MaxProbeSites)                      // make sure prober can support this site
        break;
      if (nsite > 1) { strcat(bin_message, ","); }
      if (site[nsite] == 1) {          // If a SelectedSite ...
        if (hwbin[nsite] > 255)
          strcat(bin_message, "255");             // EG4080 allows 256 bins (0..255)
        else {
          sprintf(HardBinStr, "%d", hwbin[nsite]);
          strcat(bin_message, HardBinStr);
        }
      } else
        strcat(bin_message, "0");                   // Site not selected (Tested). Put '0' in ET string for that site
      // fprintf(stdout, "Site = %c, BinMessage = %s\n", nsite, bin_message);
    } 
  }      
  gpib_port->talk(bin_message);



  /*** That's it ! -------------------------------------------------------*/

  if (TRACING) {
	sprintf(errbuf, "EG4080_OCR_GPIB::EndOfTest: Finished.\n");
	printtrace(errbuf);
  }

} // EG4080_OCR_GPIB::EndOfTest



//*** EG4080_OCR_GPIB::Resetting *************************************************************************************************//

// changed by AS for R10.8 080501
//void EG4080_OCR_GPIB::Resetting (ProgramControl *program,const char *text_msg) 
void EG4080_OCR_GPIB::Resetting (ProgramControl *,const char *) 
{

    if (TRACING) {
	sprintf(errbuf, "STDF4::Resetting: I am Here !\n");
	printtrace(errbuf);
    }
    user_reset = TRUE;

    /*** That's it ! -------------------------------------------------------*/

    if (TRACING) {
	sprintf(errbuf, "STDF4::Resetting: Finished.\n");
	printtrace(errbuf);
    }

} // EG4080_OCR_GPIB::Resetting




//*** EG4080_OCR_GPIB::EndOfReset ************************************************************************************************//

// changed by AS for R10.8 080501
//void EG4080_OCR_GPIB::EndOfReset (ProgramControl *program,const char *text_msg) 
void EG4080_OCR_GPIB::EndOfReset (ProgramControl *,const char *) 
{


  if (TRACING) {
	sprintf(errbuf, "STDF4::EndOfReset: I am Here !\n");
	printtrace(errbuf);
  }

  
  //If the reset was caused by the EIM then do NOT clear summaries
 
 if(clearSummary == TRUE) {
 
      reset_occured = TRUE;
 
  }
  
  // Old code just for reference : Now call stdf.cxx reset code.
  // if(program->clearPartialSummary() != EVXA::OK) {  //clears sublot
  //     const char * errMsg = program->getStatusBuffer();
  //     fprintf(stderr, "EG4080_GPIB clearPartialSummary: %s\n", errMsg);
  //     program->clearStatus();
  //   }
  //  if(program->clearFinalSummary() != EVXA::OK) {  //clears lot
  //    const char * errMsg = program->getStatusBuffer();
  //    fprintf(stderr, "EG4080_GPIB clearFinalSummary: %s\n", errMsg);
  //    program->clearStatus();
  // }
  //}
  
  
 

  clearSummary = TRUE; //set flag so EIM needs to reset the flag

  /*** That's it ! -------------------------------------------------------*/
  if (TRACING) {
	sprintf(errbuf, "STDF4::EndOfReset: Finished.\n");
	printtrace(errbuf);
  }
    
    
    

} // EG4080_OCR_GPIB::EndOfReset


//*** EG4080_OCR_GPIB::LoadTestProg **********************************************************************************************//

// changed by AS for R10.8 080501
//void EG4080_OCR_GPIB::LoadTestProg (ProgramControl *program, const char *text_msg) 
void EG4080_OCR_GPIB::LoadTestProg (ProgramControl *, const char *)
{

  if (TRACING) {
	sprintf(errbuf, "STDF4::LoadTestProg: Here I am !\n");
	printtrace(errbuf);
  }
  /*** That's it ! -------------------------------------------------------*/

  if (TRACING) {
	sprintf(errbuf, "STDF4::LoadTestProg: Finished.\n");
	printtrace(errbuf);
  }

} // EG4080_OCR_GPIB::LoadTestProg




//*** EG4080_OCR_GPIB::EndLoadTestProg *******************************************************************************************//

// changed by AS for R10.8 080501
//void EG4080_OCR_GPIB::EndLoadTestProg (ProgramControl *program,const char *text_msg) 
void EG4080_OCR_GPIB::EndLoadTestProg (ProgramControl *,const char *) 
{


  if (TRACING) {
	sprintf(errbuf, "STDF4::EndLoadTestProg: Here I am !\n");
	printtrace(errbuf);
  }
  /*** That's it ! -------------------------------------------------------*/

  if (TRACING) {
	sprintf(errbuf, "STDF4::EndLoadTestProg: Finished.\n");
	printtrace(errbuf);
  }


} // EG4080_OCR_GPIB::EndLoadTestProg



//*** EG4080_OCR_GPIB::CompileDate ***********************************************************************************************//
const char* EG4080_OCR_GPIB::CompileDate ()

{
    return __DATE__ " " __TIME__;


} // EG4080_OCR_GPIB::CompileDate



//------------------------------------------------------------------------------
void EG4080_OCR_GPIB::free_local_member_data( void )
{
// This is to be implemented for local member data.
} // EG4080_OCR_GPIB::free_local_member_data */

//------------------------------------------------------------------------------
EG4080_OCR_GPIB::prober_id_sw_rev::prober_id_sw_rev( void )
   : sw_part_no( 0 ),
     sw_ver_no( 0 )
{
   memset( model, 0, sizeof( model ));
   memset( sw_rev_level, 0, sizeof( sw_rev_level ));
} // EG4080_OCR_GPIB::prober_id_sw_rev::prober_id_sw_rev */

//------------------------------------------------------------------------------
EG4080_OCR_GPIB::prober_id_sw_rev::~prober_id_sw_rev( void )
{
   memset( model, 0, sizeof( model ));
   memset( sw_rev_level, 0, sizeof( sw_rev_level ));
} // EG4080_OCR_GPIB::prober_id_sw_rev::~prober_id_sw_rev */

//------------------------------------------------------------------------------
// changed by AS for R10.8 080501
//void EG4080_OCR_GPIB::prober_id_sw_rev::DebugDump( FILE* the_file, int the_indent )
void EG4080_OCR_GPIB::prober_id_sw_rev::DebugDump( FILE* , int  )
{
} // EG4080_OCR_GPIB::prober_id_sw_rev::DebugDump */

//------------------------------------------------------------------------------
EG4080_OCR_GPIB::XY_coord_offsets::XY_coord_offsets( void )
   : Xcoord( 0 ),
     Ycoord( 0 )
{
} // EG4080_OCR_GPIB::XY_coord_offsets::XY_coord_offsets */

//------------------------------------------------------------------------------
EG4080_OCR_GPIB::XY_coord_offsets::~XY_coord_offsets( void )
{
} // EG4080_OCR_GPIB::XY_coord_offsets::~XY_coord_offsets */

//------------------------------------------------------------------------------
// changed by AS for R10.8 080501
//void EG4080_OCR_GPIB::XY_coord_offsets::DebugDump( FILE* the_file, int the_indent )
void EG4080_OCR_GPIB::XY_coord_offsets::DebugDump( FILE* , int )
{
} // EG4080_OCR_GPIB::XY_coord_offsets::DebugDump */


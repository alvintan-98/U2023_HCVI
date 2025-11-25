//******************************************************************************
//
//  Module : TESEC_GPIB.cxx
//  Purpose: Source file for TESEC_GPIB
//  Modified:
//        jcp 022500  Clean up driver.
//        as  080501  Changes for R10.8
//******************************************************************************
//
// IMPORT LIBRARIES ************************************************************

#include <stdio.h>
#include <mtplib/ev_iostream.hxx>
#include <string.h>
#include <gpib.hxx>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#include "TESEC_GPIB.hxx"
#include "TESEC_GPIB.mid"


void TESEC_GPIB::use_talk (char * message)
{
    int len = strlen(message);
    char * new_msg = new char[len+3];

    strcpy(new_msg, message);
    new_msg[len] = 0xd;
    new_msg[len+1] = 0xa;
    new_msg[len+2] = '\0';
    gpib_port->talk(new_msg, len+2, TRUE);
    delete []new_msg;
}



//------------------------------------------------------------------------------
void TESEC_GPIB::init_local_member_data( void )
{
  full_sites = new int[max_handler_site + 1];
  selected_sites = new int[max_handler_site + 1];

  for (int ii=0; ii<=max_handler_site; ii++) {
    full_sites[ii] = 0 ;
    selected_sites[ii] = 0;
  }

  tesec_loaded_sites = new char[10];
  memset(tesec_loaded_sites, 0, sizeof(tesec_loaded_sites));

} // TESEC_GPIB::init_local_member_data */

//------------------------------------------------------------------------------
void TESEC_GPIB::ExtIntfInit( ProgramControl *program, const int head )
{
  char sp_srqclear = 0;

  fprintf(stderr,"\n\n\t************************\n");
  fprintf(stderr,"\t   TESEC 9588 GPIB Driver\n");
  fprintf(stderr,"\t   Initilization Complete.\n");
  fprintf(stderr,"\t        Revision 1.01\n");
  fprintf(stderr,"\t****************************\n\n\n");

  gpib_port = new eVt_gpib (eV_gpib_ph_bus, head, head, this); // Create the GPIB object (declared in DeltaFlex_GPIB.hxx)
  if (!gpib_port->initialize ())
    cerr << "Error in initializing GPIB controller for SEIKO_HM handler." << endl;
    int  usleep(300);
  gpib_port->initialize ();
  gpib_port->remote_enable ();

  num_loaded_sites = program->getNumberOfLoadedSites();
  loaded_sites = program->getLoadedSites();

  fprintf(stderr, "number_loaded_sites are %d\n",num_loaded_sites);

  // initialize flags
  EOT_flag = TRUE;

 //enable srq
  gpib_port->srq_enable ();
  
  if (gpib_port->serial_poll (sp_srqclear)) { // handler needs service
    fprintf(stderr,"sp_srqclear = 0x%x\n",sp_srqclear);
  					  }

} // TESEC_GPIB::ExtIntfInit */

//------------------------------------------------------------------------------

// changed by AS for R10.8 080501
//void TESEC_GPIB::ExtIntfInput( ProgramControl *program, int head, int hwid, int event )
void TESEC_GPIB::ExtIntfInput (ProgramControl *program, int , int , int )
{
  char sp_status = 0;
//  char bin_confirm[10];

  if (gpib_port->serial_poll (sp_status)) { // handler needs service
    fprintf(stderr,"sp_status = 0x%x\n",sp_status);

    if(sp_status == 0x40) // Tesec sends "L" to signal start of test
      return;  // don't do anything with this.  Tesec will send another SRQ.

   /* if(EOT_flag == TRUE) { // Tesec responding to bin command
      sprintf(bin_confirm, "Q");
      use_talk(bin_confirm);
      EOT_flag = FALSE;
    }
  */
   // else { // get test information
      sprintf(tesec_loaded_sites, "%c", sp_status);  // save for EOT
      //----- Determine which sites are full (have parts loaded);
      full_sites[1] = ((sp_status & 0x01) != 0);
      full_sites[2] = ((sp_status & 0x02) != 0);
      full_sites[3] = ((sp_status & 0x04) != 0);
      full_sites[4] = ((sp_status & 0x08) != 0);
      //determine which sites to be selected based on loaded sites and full sites
      int site=0;
      for (site=1; site<num_loaded_sites; site++)
	{ // go through the loaded sites
	  if (site > max_handler_site) // Make sure the handler can support this site
	    break;
	  if (full_sites[site] == 1)  // && (loaded_sites[site] == 1))
	    {
	      selected_sites[site] = 1;
	      fprintf(stderr, "selected_sites[%d] is selected\n",site);
	    }
	  else
	    selected_sites[site] = 0;
	} // go through the loaded sites

      if(num_loaded_sites < max_handler_site + 1) { //have more sites in handler than loaded
	while (site < max_handler_site + 1) { //clear these sites from selected sites
	  selected_sites[site] = 0;
	  site++;
	}
   // }

      if(program->setSelectedSites(max_handler_site+1, selected_sites) != EVXA::OK)
	;;//fprintf(stderr, "Error TESEC_GPIB setSelectedSites\n");
      if(program->start(EVXA::NO_WAIT) != EVXA::OK)
	;;//fprintf(stderr, "Error TESEC_GPIB start\n");
    }
  } // handler needs service

} // TESEC_GPIB::ExtIntfInput */

//------------------------------------------------------------------------------
// changed by AS for R10.8 080501
//void TESEC_GPIB::ExtIntfExit( ProgramControl *program, boolean last )
void TESEC_GPIB::ExtIntfExit (ProgramControl *, boolean ) 
{
 if (gpib_port != NULL)
    delete (gpib_port);

  if (full_sites != NULL) {
    delete []full_sites;
    full_sites = NULL;
  }

  if (selected_sites != NULL) {
    delete []selected_sites;
    selected_sites = NULL;
  }

  if (loaded_sites != NULL) {
    delete []loaded_sites;
    loaded_sites = NULL;
  }

  if(tesec_loaded_sites != NULL) {
    delete []tesec_loaded_sites;
    tesec_loaded_sites = NULL;
  }

} // TESEC_GPIB::ExtIntfExit */

//------------------------------------------------------------------------------
// changed by AS for R10.8 080501
//void TESEC_GPIB::StartTest( ProgramControl *program, const char *text_msg )
void TESEC_GPIB::StartTest (ProgramControl *, const char *)
{
  user_reset = FALSE;
} // TESEC_GPIB::StartTest */

//------------------------------------------------------------------------------
// changed by AS for R10.8 080501
//void TESEC_GPIB::EndOfTest( ProgramControl *program,const int array_size,
//			const int site[],const int serial[],const int hwbin[],
//			const int swbin[],const int pass[])
void TESEC_GPIB::EndOfTest( ProgramControl *,const int ,const int[] ,const int[] ,const int hwbin[],const int [],const int [])
{

 //fprintf(stderr, "DEBUG: starting EndOfTest  \n");

  if (user_reset) // Don't send Test complete if user does reset.
    return;

  char bin_message[50] = "";
  char tempbin[10] = "";

  sprintf(bin_message,"%c ",0x53);        // Put sort signal into bin message
 // strcat(bin_message, tesec_loaded_sites);  // put number of selected sites into bin message
    strcpy(bin_message,"SB");

  for(int site_num=1; site_num<3; site_num++) {
    if(site_num > max_handler_site) {
      fprintf(stderr, "ERROR TESEC_GPIB EndOfTest: site_num=%d max_handler_site=%d\n", site_num, max_handler_site);
	//     site_num, max_handler_site);
      break;
    }
    if(full_sites[site_num] == 1){ // this site has a part, bin it.
    /*  if((hwbin[site_num] > 5) || (hwbin[site_num] < 1)) { // invalid bin number
	//sprintf(tempbin, "C");  // bin to max bin number
	//strcat(bin_message, tempbin);
	;;
      }
      else {
    */
	 sprintf(tempbin,"%c",('@' + hwbin[site_num]));  // set up bin for each device
	 strcat(bin_message,tempbin);
	 full_sites[site_num] = FALSE;   // this site is no longer full
	 fprintf(stderr, "EndOfTest Binning site %d to bin %s\n", site_num, tempbin);
     // }
    } // this site had a part so bin it.
   else
      strcat(bin_message,"@");

  } // try to bin each selected site
  strcat(bin_message,"Q");
  fprintf(stderr, "EndOfTest bin_message = %s\n", bin_message);
  if(!(strstr(bin_message,"@@")))
  use_talk(bin_message);
  EOT_flag = TRUE;

} // TESEC_GPIB::EndOfTest */

//------------------------------------------------------------------------------
// changed by AS for R10.8 080501
//void TESEC_GPIB::Resetting( ProgramControl *program,const char *text_msg )
void TESEC_GPIB::Resetting (ProgramControl *,const char *) 
{
} // TESEC_GPIB::Resetting */

//------------------------------------------------------------------------------
// changed by AS for R10.8 080501
//void TESEC_GPIB::EndOfReset( ProgramControl *program,const char *text_msg )
void TESEC_GPIB::EndOfReset (ProgramControl *,const char *) 
{
} // TESEC_GPIB::EndOfReset */

//------------------------------------------------------------------------------
// changed by AS for R10.8 080501
//void TESEC_GPIB::LoadTestProg( ProgramControl *program, const char *text_msg )
void TESEC_GPIB::LoadTestProg (ProgramControl *, const char *)
{
} // TESEC_GPIB::LoadTestProg */

//------------------------------------------------------------------------------
// changed by AS for R10.8 080501
//void TESEC_GPIB::EndLoadTestProg( ProgramControl *program,const char *text_msg )
void TESEC_GPIB::EndLoadTestProg (ProgramControl *,const char *) 
{

} // TESEC_GPIB::EndLoadTestProg */

//------------------------------------------------------------------------------
const char* TESEC_GPIB::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TESEC_GPIB::CompileDate */
//------------------------------------------------------------------------------
void TESEC_GPIB::free_local_member_data( void )
{
// This is to be implemented for local member data.
} // TESEC_GPIB::free_local_member_data */

//------------------------------------------------------------------------------

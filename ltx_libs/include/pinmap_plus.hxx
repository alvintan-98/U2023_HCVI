////////////////////////////////////////////////////////////////////////////
//
//   Copyright 2001, LTX Corporation, Westwood, MA
//
//   pinmap_plus.hxx  PinMapPlus class header
//
//   Revision History:
//
//   2001-05-10  bji  Created for Status Display channel->pin->site conversions
//
////////////////////////////////////////////////////////////////////////////

#ifdef CLASS_DOC

NAME
    PinMapPlus

DESCRIPTION
    The PinmapPlus class consists of a pinmap and various convenience functions
    to query various attributes of the pinmap given known data. Updating the pinmap
    creates a useful lookup table from the pinmap data, making the necessary 
    conversions and producing a linked list of CHAN_NODE objects. These objects can 
    be used to query any desired attribute of a particular channel node. (site, pin name, 
    or PGID/instumented pin). TM name, resource, resource type, and channel name
    (as listed in the Packagetool spreadsheet) are also included per channel.

    NOTE: The tmid lookups currently only work on extms!! At some point we may want
          to create a resource table for non-external tm lookups, but for now these
          lookups can only be done for extm intruments!!

INSTRUCTIONS
    1. Create a PinMapPlus object.
    2. Load a pinmap into the object using method PinMapPlus::update_pinmap().
    3. Create the channel lookup table using method PinMapPlus::process_pinmap().               
    4. All lookup methods are now available from the PinMapPlus object.

EXAMPLES

    PinMapPlus my_pinmap;
    my_pinmap.update_pinmap(data, len); // Update the internal pinmap message
    my_pinmap.process_pinmap();         // Process the pinmap / create the channel table 
    
    if(my_pinmap.is_chan_table_valid())
      {
        // Get a list of channels in the map given a pin name and tmid
        chan_list = my_pinmap.get_chan_list_from_pin(pin_name, tmid); 

        // Get a list of pin names in the map given the tm name
        pin_list = my_pinmap.get_pin_list_from_tm_name(tm_name);
      }

#endif // CLASS_DOC

////////////////////////////////////////////////////////
//  include files
////////////////////////////////////////////////////////

#include "include/ltx_std.h"
#include "include/tc_pinmap.h"
#include "include/util.h"
#include "include/ipc_msg.hxx"
#include "include/debugger.h"
#include "include/cmds.h"
#include "evx_include/tester_resource.h"
#include "include/ll.hxx"

#define PP_MAX_NUM_PINS     1024  // Max number of pins the PinMapPlus can handle
#define PP_MAX_PIN_NAME_LEN 500   // Max length of a pin name

enum PP_LIST_TYPE { CHAN, SITE, PIN };

///////////////////////////////////////////////////////////////////////////
// CHAN_NODE Struct - Node in a channel_table linked list
// These nodes are linked to create a channel/site/pin lookup table
///////////////////////////////////////////////////////////////////////////

struct CHAN_NODE : public LL_ENTRY
{
  WORD chan;                  // Channel
  WORD site;                  // Site from corresponding Channel     
  WORD pgid;                  // PGID from corresponding Channel (ipin)
  char pin_name[100];         // pin name from PGID
  char tc_string[100];        // channel name w/TM (Ex. AP1)
  char tm_name[100];          // TM name (Ex. AP)
  ev_TesterResource resource; // Resource index from table in tester_resource.h 
  ev_TesterResourceType type; // Resource type index from tester_resource.h
  int error;
};

///////////////////////////////////////////////////////////////////////////
// CHAN_DATA Struct - Node in a compiled channel/pin list
///////////////////////////////////////////////////////////////////////////

struct CHAN_DATA : public LL_ENTRY
{
  int channel;                     // Converted channel (integer) 
  PP_LIST_TYPE type;               // Channel came from this list type

  int compare(int chan) { return !(chan == channel); };
  int compare(const char *) { return(-1); };
  int compare (const LL_ENTRY *) { return (-1) ; }
  int compare (VOID *vp, WORD n) { return LL_ENTRY::compare(vp, n); }
};

DEFINE_LL(CHAN_DATA);
DEFINE_LL(CHAN_NODE);

class PinMapPlus
{
    private:
  
      ////////////////////////////////////////////////////////////////
      // Private data.
      ////////////////////////////////////////////////////////////////      

      const char* invalid;             // Invalid string for initializing chan_node data
      int   length;                    // length of the pinmap data message
      BOOL  pinmap_valid;              // Flag indicating pinmap data is valid
      BOOL  chan_table_valid;          // Flag indicating chan_node table is valid
      CHAN_NODE_LL* chan_table_list;   // Channel Table Linked List object
      CHAN_NODE *node;                 // Pointer to the current node

      // Data holding the number of words for each instance
      int num_pii_array_words;
      int num_is_array_words;
      int num_pi_vector_words;
      int num_pa_vector_words;
      int num_pd_vector_words;      
      
      PINMAP_STRUCT pinmap;
      int processed_flag;

      // These are scratch buffers common to all methods. 
      // Each can hold the maximum channel list size. 
      char chan_list[PP_MAX_NUM_PINS*7];  
      char scratch[PP_MAX_NUM_PINS*7];    
      char local_chan_list[PP_MAX_NUM_PINS*7];  
      char local_scratch[PP_MAX_NUM_PINS*7];   

      //////////////////////////////////////////////////////////////
      // A PINMAP_STRUCT IS DEFINED AS FOLLOWS (from tc/tc_pinmap.h)
      //
      // typedef struct
      //     { 
      //     WORD *data;  /* Points to malloc'ed memory containing all pinmap and apk data */
      //     WORD n_pins;
      //     WORD n_instrs;
      //     WORD n_sites;
      //     WORD n_pin_groups;
      //     WORD first_pin_group;
      //     WORD *pin_instr_to_ipin_array; 
      //     WORD *ipin_site_to_chan_array; 
      //     WORD *pin_info_vector; 
      //     WORD *pin_activate_vector; 
      //     WORD *pin_deactivate_vector; 
      //     } PINMAP_STRUCT;
      //////////////////////////////////////////////////////////////

      ////////////////////////////////////////////////////////////////
      // Private methods.
      ////////////////////////////////////////////////////////////////

      void distribute_data();                      // Distribute the pinmap data 
      int create_chan_table();                     // Create the channel lookup table
      char* lookup_pin_name(WORD pgid);            // Get the pin name given the PGID 
      void lookup_resources(CHAN_NODE* this_node); // Set resources given pgid/site

      void initialize_chan_node(CHAN_NODE* node);      
      void initialize_chan_data_node(CHAN_DATA* node, PP_LIST_TYPE typ); 
      
      // Creating Channel Data Lists
      CHAN_DATA_LL* create_channel_list(char* list, PP_LIST_TYPE type, int tmid);
      VOID add_to_chan_data_list(char* chan_list, CHAN_DATA_LL* list, PP_LIST_TYPE type, int tmid);
      CHAN_DATA* create_chan_data_node(const char* string, PP_LIST_TYPE type);

      // Sorting Channel Data Lists
      void sort_chan_data_nodes(CHAN_DATA_LL* list);
      const char* stringify_chan_data_list(CHAN_DATA_LL* list);
      CHAN_DATA* find_channel_data(int channel, CHAN_DATA_LL* list); 
      void remove_chans_from_list(CHAN_DATA_LL* check_list, CHAN_DATA_LL* remove_list);
      void remove_chan_data(int channel, CHAN_DATA_LL* list, BOOL first_only=FALSE);    
      void combine_chan_data_lists(CHAN_DATA_LL* to_list, CHAN_DATA_LL* from_list);

      // Channel Nodes
      CHAN_NODE* find_channel(int channel, int tmid, CHAN_NODE* start_node = NULL); 
      CHAN_NODE* find_pin(char* pin, int tmid, CHAN_NODE* start_node = NULL);       
      CHAN_NODE* find_pgid(int pgid, int tmid, CHAN_NODE* start_node = NULL);       
      CHAN_NODE* find_pgid_site(int pgid, int site, int tmid, CHAN_NODE* start_node = NULL);       
      CHAN_NODE* find_site(int site, int tmid, CHAN_NODE* start_node = NULL);       
      CHAN_NODE* find_tmid(int tmid, CHAN_NODE* start_node = NULL);

      // Free malloc'd data
      void free_chan_table();
      void free_chan_data_list(CHAN_DATA_LL* list);
      void free_everything();

      public:

      ////////////////////////////////////////////////////////////////
      // Public methods.
      ////////////////////////////////////////////////////////////////      

      PinMapPlus();
       ~PinMapPlus() { free_everything(); };

      // Data delivery and processing
      void update_pinmap(WORD* data, int len); // update the internal pinmap message
      void  process_pinmap() { if(!is_pinmap_processed() && (pinmap.data)) distribute_data(); }
      int   is_pinmap_processed(){ return(processed_flag); }
      void  pinmap_needs_processing(){ processed_flag = 0; }

      // Validity testing
      BOOL is_pinmap_valid() { return(pinmap_valid); }
      BOOL is_chan_table_valid() { return(chan_table_valid); } 

      // Conversions
      char* get_pin_name_from_pgid(WORD pgid);           // get the pin name given the pgid
      const char* get_pin_from_channel(int chan, int tmid);    // get the pin name given a channel/tm
      int get_site_from_channel(int chan, int tmid);     // get the site given a channel/tm
      int get_pgid_from_channel(int chan, int tmid);     // get the pgid from a channel/tm
      int get_resource_type_from_tm_name(char* tm_name); // get the resource type from tm name

      // Channel Lists 
      const char* get_full_chan_list(char* site, char* pin, char* chan, int tmid); // Filtering
      const char* get_chan_list_from_pin(char* pin, int tmid); 
      const char* get_chan_list_from_site(int site, int tmid); 
      const char* get_chan_list_from_pin_list(char* pin_list, int tmid); 
      const char* get_chan_list_from_site_list(char* site_list, int tmid); 
      const char* get_chan_list_from_pgid(int pgid, int tmid = -1);  /* tmid optional for pgid */     
      const char* get_chan_list_from_pgid_site(int pgid, int site, int tmid = -1); 
      char* get_chan_list_from_tmid(int tmid = -1, BOOL pins=FALSE );
      char* get_chan_list_from_tm_name(char* tm_name, BOOL pins=FALSE );

      // Pin Lists 
      char* get_pin_list_from_tmid(int tmid = -1) 
            { return(get_chan_list_from_tmid(tmid,TRUE)); }
      char* get_pin_list_from_tm_name(char* tm_name) 
            { return(get_chan_list_from_tm_name(tm_name,TRUE)); }

      // Debugging                          
      void dump_chan_table(FILE* file);      // dump the contents of the chan_table (debugging)
      void dump_pinmap(FILE* file);          // dump the contents of the pinmap (debugging)
      void dump_ipin_chan_array(FILE* file); // dump the ipin array (debugging)
      void dump_chan_data_list(FILE* file, CHAN_DATA_LL* list, const char* name);
      void dump_chan_node(FILE* file, CHAN_NODE* node); // dump the chan node

    };




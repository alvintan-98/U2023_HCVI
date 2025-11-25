#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>
#include <time.h>
#include <vector>
#include <list>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/time.h>

// Enable cleardiff on the translated files:
//#define DEBUG_DIFF    

// Disable the translation to check the UNA parser for accuracy:
//#define DEBUG_NO_TRANSLATION    

// Enable run time profiling:
// #define DEBUG_TIME    

using namespace std;

string  AdapterBoard;
string  InputFile;
string  OutputFile;
string  BatchFile;
string  ListPath;
string  TesterType;
string  Extension;
string  SimName;

// Convert a string to all up-case:
inline char* strup (char* str)
{
	char* pstr = str;

    while (*pstr)
    {
        *pstr = toupper(*pstr);
        ++pstr;
    }

    return str;    
}

// Search for a string in a non-terminated buffer area. Returns NULL if not found,
// a pointer to it otherwise and len is set to what's length.
inline const char* strstr (const char* start, const char *end, const char *what, int& len)
{
	const char* pwhat = what;
    while (*pwhat && start <= end)
    {
    	if (*start == *pwhat) ++pwhat;
        else pwhat = what;    
        ++start;
    }
    return (*pwhat) ? NULL: start - (len = strlen(what));    
}

// Search for a character in a non-terminated buffer area. Returns NULL if not found,
// a pointer to it otherwise.
inline const char* strchr (const char* start, const char *end, char what)
{
    while (start <= end)
    {
    	if (*start == what) return start;
        ++start;
    }    
    return NULL;    
}

// Compare a string to a token in a non-terminated buffer area that may have leading
// white spaces. There must be at least one trailing non-alpha-numeric.
// Returns NULL if no match, a pointer to it otherwise.
inline const char* tokcmp (const char* start, const char *end, const char *what)
{
	// Remove leading spaces:
	while (start < end && isspace(*start)) ++start;
	const char* pstart = start;
    while (*what && start <= end && *start == *what) 
    {
    	++start;
        ++what;
    }
    if (*what) return NULL;
    // Check for a white space at the end:    
	if (start <= end && !isalnum(*start) && *start != '_') return pstart;
    return NULL;
}

// Search for a non-white-space character in a non-terminated buffer area. 
// Returns NULL if not found, a pointer to it otherwise.
inline const char* searchnonspace (const char* start, const char *end)
{
    while (start <= end && isspace(*start))
    	++start;
    return (start <= end) ? start: NULL;    
}

// Search for open and close brackets of a given type in a non-terminated buffer area. 
// The nested brackets are ignored. Returns pointers to the bracket locations or NULL.
// The single line argument is optional. It indicates if \n has been found. 
inline void findbrackets (const char* start, const char *end, 
						  char open_bracket, char close_bracket,
                          const char*&popen_bracket, const char*& pclose_bracket, 
                          bool* single_line = NULL)
{
	int nest_level = 0;
    popen_bracket = pclose_bracket = NULL;
    bool nlfound = false;
    while (start <= end && nest_level >= 0)
    {
    	if (*start == open_bracket)
        {
        	if (!nest_level)
            	popen_bracket = start; 
            ++nest_level;    
        }
        else if (*start == close_bracket)
        {
            --nest_level;
        	if (!nest_level)
            {
            	pclose_bracket = start; 
                if (single_line)
                	*single_line = !nlfound;
                return;
            }    
        }
        else if (*start == '\n')
        	nlfound = true;        
        ++start;
    }
}

// Search for a keyword in a non-terminated buffer area. 
// The bracketed subcontexts are ignored. Returns pointers to the keyword location or NULL
// and len is set to what's length.
inline const char* findkeyword (const char* start, const char *end, 
						  		char open_bracket, char close_bracket, 
                                const char *what, int& len)
{
	int nest_level = 0;
	const char* pwhat = what;
    while (start <= end)
    {
    	if (*start == open_bracket)
        {
        	pwhat = what;  // reset search
            ++nest_level;    
        }    
        else if (*start == close_bracket)
            --nest_level;						
        else if (!nest_level)    				// compare only at the top level
    			if (*start == *pwhat) 
                	++pwhat; 					// got another match
		        else pwhat = what;    		   	// reset search after mismatch
        ++start;
	
    	if (!*pwhat && start <= end && !isalnum(*start) && *start != '_') 
    		return start - (len = strlen(what));
    }
    return NULL;    
}

// This singleton manages board information.
class BOARD_DATABASE
{
public:
	// The type of software supporting the board:
	enum SW_SUPPORT
    {
    	SW_ALL,
    	SW_ENVISION,
    	SW_UNISON
    };

	// Storage class for board info. NULL members mean empty slot.
    // LegacyBoard indicates if the board is Unison-only or not.
	struct BOARD_INFO
    {
    	const char* Name;
    	const char* PartNumber;
    	const char* Driver;
        bool		InTesthead;
        SW_SUPPORT  SWSupport;
        unsigned	ChannelNum;
        
        BOARD_INFO (const char* name, const char* part_number, unsigned channel_num,
                   const char* driver = NULL, bool in_testhead = true, 
                   SW_SUPPORT sw_support = SW_ALL):
                   Name(name), PartNumber(part_number), Driver(driver),
                   InTesthead(in_testhead), SWSupport(sw_support),
                   ChannelNum(channel_num) {}

        BOARD_INFO ():
                   Name(NULL), PartNumber(NULL), Driver(NULL),
                   InTesthead(true), SWSupport(SW_ALL),
                   ChannelNum(0) {}
        
        bool IsValid() const
        {return (Name != NULL);}

        bool IsInTesthead() const
        {return InTesthead;}

        SW_SUPPORT GetSWSupport() const
        {return SWSupport;}
    };

private:    

	// Instance:
    static BOARD_DATABASE* Instance;

	// Rack content per slot. 
    vector<BOARD_INFO> RackInventory;

	// Testhead content per slot:
    vector<BOARD_INFO> TestheadInventory;

	// Constructor. 
	BOARD_DATABASE () {}

public:

	// Obtain singleton:
    static BOARD_DATABASE& GetInstance()
    {if (!Instance) Instance = new BOARD_DATABASE();
     return *Instance;}
                        
	// Add board to inventory. Replace only if the new
    // board has more channels.        
	void AddBoard (int slot, const BOARD_INFO& board)                   
    {
    	if (!board.IsValid()) return;
    	
        vector<BOARD_INFO>& inventory = board.IsInTesthead() ? 
        	TestheadInventory: RackInventory; 
    	int gap_size = slot - inventory.size();
        if (gap_size > 0)
        {
        	inventory.insert (inventory.end(), gap_size, BOARD_INFO());
        	inventory.push_back (board);        
        }    
        else if (gap_size == 0)
        	inventory.push_back (board);        
        else
        {
        	BOARD_INFO& existing_board = inventory[slot];
        	if (existing_board.IsValid() && 
            	existing_board.ChannelNum >= board.ChannelNum)
            {/* old board is equal or better, do nothing*/}
            else   
        		existing_board = board;
        }    
    }

	// Get rack inventory slot count:
    int GetRackSlotCount() const {return RackInventory.size();}

	// Get rack slot info:
    const BOARD_INFO& GetRackBoard(int slot) 
    {return (slot < RackInventory.size()) ? RackInventory[slot]: NullBoardInfo;}

	// Get testhead inventory slot count:
    int GetTestheadSlotCount() const {return TestheadInventory.size();}

	// Get testhead slot info:
    const BOARD_INFO& GetTestheadBoard(int slot) 
    {return (slot < TestheadInventory.size()) ? TestheadInventory[slot]: NullBoardInfo;}
    
	// Invalid board:
    const BOARD_INFO NullBoardInfo;    
};
BOARD_DATABASE* BOARD_DATABASE::Instance = NULL;

// This is the base class for a tester simulator generator.
class SIM_GENERATOR
{
protected:

	// Infrastructure type and variation:
    const char* InfrastructureType;
    const char* InfrastructureVariation;
    
    // Digital baseline:
    int	DigitalBaseline;
    
    // Output a unison_config board entry, return 1 on success, 0 otherwise.
    int WriteUnisonBoardEntry (FILE* f, int slot,
    	const BOARD_DATABASE::BOARD_INFO& board) const
    {
		// Skip empty slots and Unison boards:
		BOARD_DATABASE::SW_SUPPORT sw_support = board.GetSWSupport();       
        if (!board.IsValid() || 
           (sw_support != BOARD_DATABASE::SW_ALL && 
           	sw_support != BOARD_DATABASE::SW_UNISON)) return 1; 
        int ret;
		if (board.Driver)
        	ret = fprintf (f, "S%-d = %s,    %s,    %s\n", slot,
            	board.Name, board.PartNumber, board.Driver);
        else    
        	ret = fprintf (f, "S%-d = %s,    %s\n", slot, 
            	board.Name, board.PartNumber);
    	
        return (!ret) ? 0: 1; 
    }

    // Output unison_config, return 1 on success, 0 otherwise.
	int WriteUnisonConfig(string path) const 
    {
    	string config_file_name = path + "/unison_config";
	    FILE* f = fopen (config_file_name.c_str(), "w+");

		// Write infrastructure and baseline:
    	if (!f || 
        	!fprintf (f, "[infrastructure]\ntype = %s\nvariation = %s\n\n[Baselines]\nDigitalBaseline = %-d\n\n", 
        		InfrastructureType, InfrastructureVariation, DigitalBaseline))
        {
			cout << "ERROR: Cannot access file (" << config_file_name << ")!" << endl;
    	    return 0;
        }    

        // Write rack inventory:
		if (!fprintf (f, "[RackInventory]\n"))
        {
			cout << "ERROR: Cannot access file (" << config_file_name << ")!" << endl;
    	    return 0;
        }    
        BOARD_DATABASE& bdb = BOARD_DATABASE::GetInstance();
        int rack_slot_count = bdb.GetRackSlotCount();
        for (int slot = 0; slot < rack_slot_count; ++slot)
        {
            int ret = WriteUnisonBoardEntry (f, slot, bdb.GetRackBoard(slot));
            if (!ret) return 0;
        } 

        // Write testhead inventory:
		if (!fprintf (f, "\n[TestHeadInventory]\n"))
        {
			cout << "ERROR: Cannot access file (" << config_file_name << ")!" << endl;
    	    return 0;
        }    
        int head_slot_count = bdb.GetTestheadSlotCount();
        for (int slot = 0; slot < head_slot_count; ++slot)
        {
            int ret = WriteUnisonBoardEntry (f, slot, bdb.GetTestheadBoard(slot));
            if (!ret) return 0;
        } 
		fprintf (f, "\n");
		fclose (f);
    	return 1;
    }

    // Add Red Dragon connection map to unison_config, return 1 on success, 0 otherwise.
    int WriteRDOddConnectionMap(string path) const 
    {
        string config_file_name = path + "/unison_config";
        FILE* f = fopen(config_file_name.c_str(), "a");
        
        if (!f ||
        !fprintf(f, "[RFConnectionMap]\n"
                    "RFGEN1_I  =  SWGHSB8_J7\n"
                    "RFGEN1_Q  =  SWGHSB8_J8\n"
                    "RFGEN3_I  =  SWGHSB9_J7\n"
                    "RFGEN3_Q  =  SWGHSB9_J8\n"
                    "RF32MSB1_J7  =  WDSP6_J_DIG_1_A\n"
                    "RF32MSB1_J12 =  WDSP6_J_DIG_2_A\n"
                    "RF32MSB1_J2  =  WDSP6_J_DIG_3_A\n"
                    "RF32MSB1_J14 =  WDSP6_J_DIG_4_A\n"))
        {
            cout << "ERROR: Cannot access file (" << config_file_name << ")!" << endl;
            return 0;
        }

        fclose(f);
        return 1;
    }

    // Add Red Dragon connection map to unison_config, return 1 on success, 0 otherwise.
    int WriteRDDualConnectionMap(string path) const
    {
        string config_file_name = path + "/unison_config";
        FILE *f = fopen(config_file_name.c_str(), "a");

        if (!f ||
            !fprintf(f, "[RFConnectionMap]\n"
                        "RFGEN1_I  =  SWGHSB8_J7\n"
                        "RFGEN1_Q  =  SWGHSB8_J8\n"
                        "RFGEN2_I  =  SWGHSB9_J7\n"
                        "RFGEN2_Q  =  SWGHSB9_J8\n"
                        "RF32MSB1_J7  =  WDSP6_J_DIG_1_A\n"
                        "RF32MSB1_J12 =  WDSP6_J_DIG_2_A\n"
                        "RF32MSB1_J2  =  WDSP6_J_DIG_3_A\n"
                        "RF32MSB1_J14 =  WDSP6_J_DIG_4_A\n"
                        "RF32MSB2_J7  =  WDSP7_J_DIG_1_A\n"
                        "RF32MSB2_J12 =  WDSP7_J_DIG_2_A\n"
                        "RF32MSB2_J2  =  WDSP7_J_DIG_3_A\n"
                        "RF32MSB2_J14 =  WDSP7_J_DIG_4_A\n"))
        {
            cout << "ERROR: Cannot access file (" << config_file_name << ")!" << endl;
            return 0;
        }

        fclose(f);
        return 1;
    }

    // Add RF32 connection map to unison_config, return 1 on success, 0 otherwise.
	int WriteRF32ConnectionMap(string path, int swg_slot, int dig_slot) const 
    {
    	string config_file_name = path + "/unison_config";
	    FILE* f = fopen (config_file_name.c_str(), "a");

    	if (!f ||
        	!fprintf (f, "[RFConnectionMap]\nRFGEN1_I = SWGHSB%-d_J7\nRFGEN1_Q = SWGHSB%-d_J8\nRF32MSB1_J7 = DIGHSB%-d_J7\nRF32MSB2_J7 = DIGHSB%-d_J8\n\nSWGHSB%-d_J1 = DIGHSB%-d_J1\n", 
        	swg_slot, swg_slot, dig_slot, dig_slot, swg_slot, dig_slot))
        {
			cout << "ERROR: Cannot access file (" << config_file_name << ")!" << endl;
    	    return 0;
        }    
		fclose (f);
    	return 1;
    }

    // Add RF16 connection map to unison_config, return 1 on success, 0 otherwise.
	int WriteRF16ConnectionMap(string path, int swg_slot, int dig_slot) const 
    {
    	string config_file_name = path + "/unison_config";
	    FILE* f = fopen (config_file_name.c_str(), "a");

    	if (!f ||
        	!fprintf (f, "[RFConnectionMap]\nRFGEN1_I = SWGHSB%-d_J7\nRFGEN1_Q = SWGHSB%-d_J8\nRF16MSB1_J8 = DIGHSB%-d_J7\nRF16MSB2_J8 = DIGHSB%-d_J8\n\nSWGHSB%-d_J1 = DIGHSB%-d_J1\n", 
        	swg_slot, swg_slot, dig_slot, dig_slot, swg_slot, dig_slot))
        {
			cout << "ERROR: Cannot access file (" << config_file_name << ")!" << endl;
    	    return 0;
        }    
		fclose (f);
    	return 1;
    }

    // Output a user_config board entry, return 1 on success, 0 otherwise.
    int WriteEnVisionBoardEntry (FILE* f, int slot,
    	const BOARD_DATABASE::BOARD_INFO& board) const
    {
		// Skip empty slots and Unison boards:
		BOARD_DATABASE::SW_SUPPORT sw_support = board.GetSWSupport();       
        if (!board.IsValid() || 
           (sw_support != BOARD_DATABASE::SW_ALL && 
           	sw_support != BOARD_DATABASE::SW_ENVISION)) return 1; 
        int ret;
		if (board.Driver)
        	ret = fprintf (f, "P%-d : %s     %s     -%s\n", slot,
            	board.Name, board.PartNumber, board.Driver);
        else    
        	ret = fprintf (f, "P%-d : %s     %s\n", slot, 
            	board.Name, board.PartNumber);
    	
        return (!ret) ? 0: 1; 
    }

    // Output user_config, return 1 on success, 0 otherwise.
	int WriteUserConfig(string path) const 
    {
    	string config_file_name = path + "/user_config";
	    FILE* f = fopen (config_file_name.c_str(), "w+");

		// Write infrastructure and baseline:
    	if (!f || 
        	!fprintf (f, "VX_BASELINE %-d\nMAX_DIGITAL_PIN 1024\nHEAD_COUNT 1\n\n", 
        		DigitalBaseline))
        {
			cout << "ERROR: Cannot access file (" << config_file_name << ")!" << endl;
    	    return 0;
        }    

        // Write rack inventory:
		if (!fprintf (f, "CRATE\t100 : CX_CRATE\n"))
        {
			cout << "ERROR: Cannot access file (" << config_file_name << ")!" << endl;
    	    return 0;
        }    
        BOARD_DATABASE& bdb = BOARD_DATABASE::GetInstance();
        int rack_slot_count = bdb.GetRackSlotCount();
        for (int slot = 1; slot < rack_slot_count; ++slot)
        {
            int ret = WriteEnVisionBoardEntry (f, slot, bdb.GetRackBoard(slot));
            if (!ret) return 0;
        } 

        // Write testhead inventory:
		if (!fprintf (f, "\nCRATE\t101 : %s_TESTHEAD\n", InfrastructureVariation))
        {
			cout << "ERROR: Cannot access file (" << config_file_name << ")!" << endl;
    	    return 0;
        }    
        int head_slot_count = bdb.GetTestheadSlotCount();
        for (int slot = 1; slot < head_slot_count; ++slot)
        {
            int ret = WriteEnVisionBoardEntry (f, slot, bdb.GetTestheadBoard(slot));
            if (!ret) return 0;
        } 
		fprintf (f, "\n");
		fclose (f);
    	return 1;
    }

    // Output sys_pwr_up, return 1 on success, 0 otherwise.
	int WriteSysPwrUp(string path) const 
    {
    	string sys_pwrup_name = path + "/sys_pwr_up";
	    FILE* f = fopen (sys_pwrup_name.c_str(), "w+");
		if (!f || 
        	!fprintf (f, "power_up user_config\n") ||
        	!fprintf (f, "install_tc_extm extm_01 --ovi\n") ||
        	!fprintf (f, "install_tc_extm extm_03 --rf\n") ||
        	!fprintf (f, "install_tc_extm extm_05 --cx\n") ||
        	!fprintf (f, "install_tc_extm hvvi\n") ||
        	!fprintf (f, "install_tc_extm dighr\n") ||
        	!fprintf (f, "install_tc_extm awghr\n") ||
        	!fprintf (f, "install_tc_extm awghsb\n") ||
        	!fprintf (f, "install_tc_extm dighsb\n") ||
        	!fprintf (f, "install_tc_extm hcovi\n") ||
        	!fprintf (f, "install_tc_extm padps1\n") ||
        	!fprintf (f, "install_tc_extm qtmu\n") ||
        	!fprintf (f, "install_tc_extm qfvi\n") ||
        	!fprintf (f, "install_tc_extm dctm\n") ||
        	!fprintf (f, "install_tc_extm digital\n"))
        {
			cout << "ERROR: Cannot access file (" << sys_pwrup_name << ")!" << endl;
    	    return 0;
        }    
		fclose (f);
        return 1;
	}    

public:
	// Constructor. 
	SIM_GENERATOR (const char* infrastructure_type, 
    			   const char* infrastructure_variation,
                   int		   digital_baseline):
                   InfrastructureType (infrastructure_type),
                   InfrastructureVariation (infrastructure_variation),
                   DigitalBaseline (digital_baseline) {}
                   
    virtual ~SIM_GENERATOR() {}

    // Create the files in the pwrup directory.
    // Return 1 on success, 0 on failure and 2 for a warning.             
	virtual int CreatePwrupFiles(string pwrup_path) const {return 1;}
};

// This is the tester simulator generator for DMD
class DMD_SIM_GENERATOR: public SIM_GENERATOR
{
public:
	// Constructor. 
	DMD_SIM_GENERATOR (const char* infrastructure_type, 
    			       const char* infrastructure_variation,
                       int		 	digital_baseline):
    	SIM_GENERATOR (infrastructure_type, infrastructure_variation,
        			   digital_baseline) {}
                   
    // Create the files in the pwrup directory.
    // Return 1 on success, 0 on failure and 2 for a warning.             
	virtual int CreatePwrupFiles(string pwrup_path) const 
    {
    	// Add DIBU to board database if it isn't already:
    	BOARD_DATABASE& bdb = BOARD_DATABASE::GetInstance();
        bdb.AddBoard(9, BOARD_DATABASE::BOARD_INFO("DMD_DIBU", "671-7045-09-?-?", 72));

    	// Write the powerup file:
		return WriteUnisonConfig(pwrup_path);
    }
};

// This is the tester simulator generator for DMDx
class DMDX_SIM_GENERATOR: public SIM_GENERATOR
{
public:
    // Constructor. 
    DMDX_SIM_GENERATOR (const char* infrastructure_type, 
                        const char* infrastructure_variation,
                        int         digital_baseline):
        SIM_GENERATOR (infrastructure_type, infrastructure_variation,
                       digital_baseline) {}
                   
    // Create the files in the pwrup directory.
    // Return 1 on success, 0 on failure and 2 for a warning.             
    virtual int CreatePwrupFiles(string pwrup_path) const
    {
        // Add SDU THCTLs to board database:
        BOARD_DATABASE &bdb = BOARD_DATABASE::GetInstance();
        bdb.AddBoard(0, BOARD_DATABASE::BOARD_INFO("PHX_SDU ", " 979-1300-00-?-?", 0));
        bdb.AddBoard(30, BOARD_DATABASE::BOARD_INFO("PHX_THCTL", "979-1297-01-?-?", 0));
        bdb.AddBoard(62, BOARD_DATABASE::BOARD_INFO("PHX_THCTL", "979-1297-01-?-?", 0));

        // Add Red Dragon support:
        const BOARD_DATABASE::BOARD_INFO& board20 = bdb.GetTestheadBoard(20);
        const BOARD_DATABASE::BOARD_INFO& board21 = bdb.GetTestheadBoard(21);
        bool isSlot20RedDragon = (board20.IsValid() && (strcmp(board20.Name, "RED_DRAGON") == 0));
        bool isSlot21RedDragon = (board21.IsValid() && (strcmp(board21.Name, "RED_DRAGON") == 0));
        bool isRedDragonOddBrickSetup  = (isSlot20RedDragon && !isSlot21RedDragon); // Odd  brick version
        bool isRedDragonDualBrickSetup = (isSlot20RedDragon &&  isSlot21RedDragon); // Dual brick version

        bool rf32_present = ((board20.IsValid() && (strcmp(board20.Name, "RF32_BRICK") == 0)) ||
                             (board21.IsValid() && (strcmp(board21.Name, "RF32_BRICK") == 0)));
        bool rd_present   = ((isSlot20RedDragon) || (isSlot21RedDragon));
        bool any_rf_present = (rf32_present || rd_present);

        // Add Red Dragon support
        if (rd_present)
        {
            // Add Rack Inventory
            bdb.AddBoard(1, BOARD_DATABASE::BOARD_INFO("RFE_GEN_SGMA_12G_ATN_MOD",  "118-8422-00-AA-110629",  0, NULL, false));
            bdb.AddBoard(5, BOARD_DATABASE::BOARD_INFO("RFE_GEN_SGMA_12G",          "118-8258-01-?-104052",   0, NULL, false));

            if (isRedDragonOddBrickSetup) // Odd brick version
            {
                // Add additional Rack Inventory
                bdb.AddBoard(3, BOARD_DATABASE::BOARD_INFO("RFE_GEN_SGMA_12G_ATN_MOD",  "118-8422-00-AA-110631 ", 0, NULL, false));

                // Add Test Head Inventory
                bdb.AddBoard(1,  BOARD_DATABASE::BOARD_INFO("PHX_RF32_ADAPTER","979-1382-00-?-?", 0));  // RF Adapter
                bdb.AddBoard(6,  BOARD_DATABASE::BOARD_INFO("PHX_WDSP",        "979-1847-00-?-?", 2));  // Digitizer
                bdb.AddBoard(8,  BOARD_DATABASE::BOARD_INFO("PHX_SWGHSB",      "982-1157-00-?-?", 2));  // AWG (Arbitrary Waveform Generator)
                bdb.AddBoard(9,  BOARD_DATABASE::BOARD_INFO("PHX_SWGHSB",      "982-1157-00-?-?", 2));  // AWG (Arbitrary Waveform Generator)
                bdb.AddBoard(20, BOARD_DATABASE::BOARD_INFO("RED_DRAGON",      "979-1748-00-?-?", 2));
            }
            else if (isRedDragonDualBrickSetup) // Dual brick version
            {
                // Add additional Rack Inventory
                bdb.AddBoard(2, BOARD_DATABASE::BOARD_INFO("RFE_GEN_SGMA_12G_ATN_MOD",  "118-8422-00-AA-110631 ", 0, NULL, false));
                
                // Add Test Head Inventory
                bdb.AddBoard(1,  BOARD_DATABASE::BOARD_INFO("PHX_RF32_ADAPTER","979-1382-00-?-?", 0));  // RF Adapter  
                bdb.AddBoard(6,  BOARD_DATABASE::BOARD_INFO("PHX_WDSP",        "979-1847-00-?-?", 2));  // Digitizer
                bdb.AddBoard(7,  BOARD_DATABASE::BOARD_INFO("PHX_WDSP",        "979-1847-00-?-?", 2));  // Digitizer
                bdb.AddBoard(8,  BOARD_DATABASE::BOARD_INFO("PHX_SWGHSB",      "982-1157-00-?-?", 2));  // AWG (Arbitrary Waveform Generator)
                bdb.AddBoard(9,  BOARD_DATABASE::BOARD_INFO("PHX_SWGHSB",      "982-1157-00-?-?", 2));  // AWG (Arbitrary Waveform Generator)
                bdb.AddBoard(20, BOARD_DATABASE::BOARD_INFO("RED_DRAGON",      "979-1748-00-?-?", 2));
                bdb.AddBoard(21, BOARD_DATABASE::BOARD_INFO("RED_DRAGON",      "979-1748-00-?-?", 2));
            }
        }
        // Add other RF32 support
        else if (rf32_present)
        {
            // Add Test Head Inventry
            bdb.AddBoard(1, BOARD_DATABASE::BOARD_INFO("PHX_RF32_ADAPTER", "979-1382-00-?-?", 0));
            bdb.AddBoard(2, BOARD_DATABASE::BOARD_INFO("PHX_SWGHSB", "982-1157-00-?-?", 2));
            bdb.AddBoard(3, BOARD_DATABASE::BOARD_INFO("PHX_DIGHSB", "982-1004-00-?-?", 2));
            bdb.AddBoard(1, BOARD_DATABASE::BOARD_INFO("RFE_GEN_SGMA_6G", "118-8259-00-?-?", 0, NULL, false));
            bdb.AddBoard(2, BOARD_DATABASE::BOARD_INFO("RFE_GEN_SGMA_6G", "118-8259-00-?-?", 0, NULL, false));
            bdb.AddBoard(3, BOARD_DATABASE::BOARD_INFO("RFE_GEN_SGMA_6G", "118-8259-00-?-?", 0, NULL, false));
            bdb.AddBoard(4, BOARD_DATABASE::BOARD_INFO("RFE_GEN_SGMA_6G", "118-8259-00-?-?", 0, NULL, false));
            bdb.AddBoard(5, BOARD_DATABASE::BOARD_INFO("RFE_GEN_SGMA_12G", "118-8258-00-?-?", 0, NULL, false));
        }

        // Write the powerup file:
        int ret = WriteUnisonConfig(pwrup_path);
        if (!ret) return 0;
        if (any_rf_present) {
            if (rf32_present)
                ret = WriteRF32ConnectionMap(pwrup_path, 2, 3);
            else if (isRedDragonOddBrickSetup) // Odd brick version
                ret = WriteRDOddConnectionMap(pwrup_path);
            else if (isRedDragonDualBrickSetup) // Dual brick version
                ret = WriteRDDualConnectionMap(pwrup_path);
        }

        return ret;
    }
};

// This is the tester simulator generator for DxV
class DXV_SIM_GENERATOR: public SIM_GENERATOR
{
public:
	// Constructor. 
	DXV_SIM_GENERATOR (const char* infrastructure_type, 
    			        const char* infrastructure_variation,
                     	int		 	digital_baseline):
    	SIM_GENERATOR (infrastructure_type, infrastructure_variation,
        			   digital_baseline) {}
                   
    // Create the files in the pwrup directory.
    // Return 1 on success, 0 on failure and 2 for a warning.             
	virtual int CreatePwrupFiles(string pwrup_path) const 
    {
        // Add THCTLs to board database:
        BOARD_DATABASE& bdb = BOARD_DATABASE::GetInstance();
        bdb.AddBoard(30, BOARD_DATABASE::BOARD_INFO("PHX_VBP", "974-1675-01-?-?", 0));
 
        // Write the powerup file:
        return WriteUnisonConfig(pwrup_path);
    }
};

// This is the tester simulator generator for the X series.
class X_SIM_GENERATOR: public SIM_GENERATOR
{
public:
	// Constructor. 
	X_SIM_GENERATOR (const char* infrastructure_type, 
    		  	     const char* infrastructure_variation,
                     int		 digital_baseline):
    	SIM_GENERATOR (infrastructure_type, infrastructure_variation,
        			   digital_baseline) {}
                   
    // Create the files in the pwrup directory.
    // Return 1 on success, 0 on failure and 2 for a warning.             
	virtual int CreatePwrupFiles(string pwrup_path) const 
    {
    	// Add system boards:
    	BOARD_DATABASE& bdb = BOARD_DATABASE::GetInstance();
        bdb.AddBoard(24, BOARD_DATABASE::BOARD_INFO("GPIB_HP3458A", 			"874-5193-00-?-?",  1, "ovi", false, BOARD_DATABASE::SW_ENVISION)); // in rack
        bdb.AddBoard(1,  BOARD_DATABASE::BOARD_INFO("STEPBUSII_ADAP_NEW", 		"974-026-00-?-?",   6, "ovi"));
        bdb.AddBoard(17, BOARD_DATABASE::BOARD_INFO("TH_TMBDFX_DIR_TMP_REFCLK", "974-1110-00-?-?", 17, "ovi"));
        if (!strcmp(InfrastructureVariation, "LX"))
        {
        	bdb.AddBoard(0,  BOARD_DATABASE::BOARD_INFO("LX_BACKPLANE", 		"956-1030-00-?-?", 0));
        }
        else if (!strcmp(InfrastructureVariation, "MX"))
        {
        	bdb.AddBoard(0,  BOARD_DATABASE::BOARD_INFO("MX_BACKPLANE", 		"956-1030-00-?-?",0));
        	bdb.AddBoard(32, BOARD_DATABASE::BOARD_INFO("MX_BACKPLANE", 		"956-1030-00-?-?",0,  "ovi"));
        	bdb.AddBoard(33, BOARD_DATABASE::BOARD_INFO("STEPBUSII_ADAP_NEW", 	"974-026-00-?-?", 6,  "ovi"));
        	bdb.AddBoard(49, BOARD_DATABASE::BOARD_INFO("TH_TMBDFX_DIR_TMP", 	"974-1108-00-?-?",17, "ovi"));
        }
        else // EX
        {
        	bdb.AddBoard(0,  BOARD_DATABASE::BOARD_INFO("EX_BACKPLANE", 		"956-249-01-?-?", 0));
        	bdb.AddBoard(32, BOARD_DATABASE::BOARD_INFO("EX_BACKPLANE", 		"956-249-01-?-?", 0, "ovi"));
        	bdb.AddBoard(64, BOARD_DATABASE::BOARD_INFO("EX_BACKPLANE", 		"956-249-01-?-?", 0, "ovi"));
        	bdb.AddBoard(96, BOARD_DATABASE::BOARD_INFO("EX_BACKPLANE", 		"956-249-01-?-?", 0, "ovi"));

        	bdb.AddBoard(33, BOARD_DATABASE::BOARD_INFO("STEPBUSII_ADAP_NEW", 	"974-026-00-?-?", 6, "ovi"));
        	bdb.AddBoard(65, BOARD_DATABASE::BOARD_INFO("STEPBUSII_ADAP_NEW", 	"974-026-00-?-?", 6, "ovi"));
        	bdb.AddBoard(97, BOARD_DATABASE::BOARD_INFO("STEPBUSII_ADAP_TERM", 	"974-1046-00-?-?",6, "ovi"));

        	bdb.AddBoard(49, BOARD_DATABASE::BOARD_INFO("TH_TMBDFX_DIR_TMP", 	"974-1108-00-?-?",17, "ovi"));
        	bdb.AddBoard(81, BOARD_DATABASE::BOARD_INFO("TH_TMBDFX_DIR_TMP", 	"974-1108-00-?-?",17, "ovi"));
        	bdb.AddBoard(113,BOARD_DATABASE::BOARD_INFO("TH_TMBDFX_DIR_TMP", 	"974-1108-00-?-?",17, "ovi"));
        }

		// Add a digital board if missing because the digital drivers will try to talk to it anyway:
        if (!bdb.GetTestheadBoard(16).IsValid()) 
        	bdb.AddBoard(16, BOARD_DATABASE::BOARD_INFO("TH_PECFX", "974-1008-04-?-?", 16, "ovi"));
        
		// Add RF support boards if necessary:
        bool rf16_present = false;
        bool rf32_present = false;
        if ((bdb.GetTestheadBoard(228).IsValid() && strstr(bdb.GetTestheadBoard(228).Name, "RF16"))  || 
        	(bdb.GetTestheadBoard(229).IsValid() && strstr(bdb.GetTestheadBoard(229).Name, "RF16")))
        {
        	bdb.AddBoard(225, BOARD_DATABASE::BOARD_INFO("CX_SBC", 		"956-227-00-?-?",  0, "rf"));
        	bdb.AddBoard(9,  BOARD_DATABASE::BOARD_INFO("SWGHSB", 		"974-1157-00-?-?", 2, "awghsb"));
        	bdb.AddBoard(12, BOARD_DATABASE::BOARD_INFO("DIGHSB", 		"974-1004-03-?-?", 2, "dighsb"));
        	bdb.AddBoard(1, BOARD_DATABASE::BOARD_INFO("RFE_GEN_SMA",  	"875-0800-00-?-?", 0, "rf", false)); // in rack
        	bdb.AddBoard(2, BOARD_DATABASE::BOARD_INFO("RFE_GEN_SMATE", "875-0799-00-?-?", 0, "rf", false)); // in rack
        	bdb.AddBoard(9, BOARD_DATABASE::BOARD_INFO("RFE_GEN_SMATE", "875-0799-00-?-?", 0, "rf", false)); // in rack
            rf16_present = true;
        }
		else if ((bdb.GetTestheadBoard(228).IsValid() && strstr(bdb.GetTestheadBoard(228).Name, "RF32"))  || 
        	     (bdb.GetTestheadBoard(229).IsValid() && strstr(bdb.GetTestheadBoard(229).Name, "RF32")))
        {
        	bdb.AddBoard(225, BOARD_DATABASE::BOARD_INFO("CX_SBC", 			"956-227-00-?-?",  0, "rf"));
        	bdb.AddBoard(9,  BOARD_DATABASE::BOARD_INFO("SWGHSB", 			"974-1157-00-?-?", 2, "awghsb"));
        	bdb.AddBoard(12, BOARD_DATABASE::BOARD_INFO("DIGHSB", 			"974-1004-03-?-?", 2, "dighsb"));
        	bdb.AddBoard(1, BOARD_DATABASE::BOARD_INFO("RFE_GEN_SGMA_6G",  	"118-8259-00-?-?", 0, NULL, false, BOARD_DATABASE::SW_UNISON));
        	bdb.AddBoard(2, BOARD_DATABASE::BOARD_INFO("RFE_GEN_SGMA_6G",  	"118-8259-00-?-?", 0, NULL, false, BOARD_DATABASE::SW_UNISON));
        	bdb.AddBoard(3, BOARD_DATABASE::BOARD_INFO("RFE_GEN_SGMA_6G",  	"118-8259-00-?-?", 0, NULL, false, BOARD_DATABASE::SW_UNISON));
        	bdb.AddBoard(4, BOARD_DATABASE::BOARD_INFO("RFE_GEN_SGMA_6G",  	"118-8259-00-?-?", 0, NULL, false, BOARD_DATABASE::SW_UNISON));
        	bdb.AddBoard(5, BOARD_DATABASE::BOARD_INFO("RFE_GEN_SGMA_12G", 	"118-8258-00-?-?", 0, NULL, false, BOARD_DATABASE::SW_UNISON));
            rf32_present = true;
        }
            
    	// Write the powerup files:
        if (!WriteSysPwrUp(pwrup_path) ||
            !WriteUserConfig(pwrup_path))
        	return 0;
        
        // Ensure unison_config is newer, otherwise it will be updated at powerup:    
        sleep(1);    
        
        int ret = WriteUnisonConfig(pwrup_path);
        if (!ret) return 0;
        if (rf16_present)
            ret = WriteRF16ConnectionMap(pwrup_path, 9, 12);
        else    
            ret = WriteRF32ConnectionMap(pwrup_path, 9, 12);
        return ret;
    }
};


// This is the base class for a tester resource name translator. The purpose of it is to translate
// names like <old prefix><instance#>[suffix] to Slot<#>.<new prefix><board chan#>[suffix].
// For example: AWGHSB1AP becomes Slot6.AWG_1_AP. The channel numbers are 1-based.
// It also handles the @ notation (e.g. @AWGHSB1AP).
class RESOURCE_TRANSLATOR
{
protected:

	// Resource type information:
	struct RESOURCE_TYPE_INFO
    {
	// Resource type name:
    	const char* Name;

	    // Board info to add to the board database: 
    	BOARD_DATABASE::BOARD_INFO BoardInfo;
        
    	RESOURCE_TYPE_INFO (const char* name, const BOARD_DATABASE::BOARD_INFO& board_info):
        					Name(name), BoardInfo(board_info) {}

    	RESOURCE_TYPE_INFO (const RESOURCE_TYPE_INFO& other)
        {*this = other;}

    	RESOURCE_TYPE_INFO& operator= (const RESOURCE_TYPE_INFO& other)
        {Name = other.Name; BoardInfo = other.BoardInfo; return *this;}
    };
    

	// Resource type array:
    vector<RESOURCE_TYPE_INFO> ResourceTypes;

	// Prefixes:
    const string OldPrefix, NewPrefix;
    
    // Instance offset (0 or 1 - typically for non digital):
    const int InstanceOffset;
    
    // Valid slots, terminated with a negative value:
    const int* ValidSlots;

    // Number of valid slots:
    int ValidSlotsNum;

    // Buffer to compose the translated name:
    static char Buffer[];


public:
	// Add a resource type if more than 1 are needed.
	void AddResourceType(const char* resource_type_name, 
    					 const BOARD_DATABASE::BOARD_INFO& board_info) 
    {
    	if (resource_type_name)
        	ResourceTypes.push_back(RESOURCE_TYPE_INFO(resource_type_name, board_info));
    }                        

	// Constructor. Note that the array of valid slots needs to be terminated with a 
    // negative value. If the resource_type_name is not NULL, the pair or it and the 
    // board info will be added to the ResourceTypes array.
	RESOURCE_TRANSLATOR (const char* resource_type_name, 
    					 const char* old_prefix, const char* new_prefix, 
                         const int instance_offset, const int* valid_slots, 
                         const BOARD_DATABASE::BOARD_INFO& board_info):
                        OldPrefix(old_prefix), NewPrefix(new_prefix),
                        ValidSlots(valid_slots),
                        InstanceOffset(instance_offset), ValidSlotsNum(0) 
    {
		AddResourceType(resource_type_name, board_info);
        
    	// Find the slot array size:
        if (!ValidSlots) return;
        while (ValidSlots[ValidSlotsNum] >=0 )
        	++ValidSlotsNum;
    }
                        
	virtual ~RESOURCE_TRANSLATOR() {}

	// Return a resource type name for a given index, NULL if invalid.
	const char* GetResourceTypeName(unsigned index) const 
    {return (ResourceTypes.size() > index) ? ResourceTypes[index].Name: NULL;}                        

	// Return the board info for a given resource type index.
    const BOARD_DATABASE::BOARD_INFO& GetBoardInfo(unsigned index) const 
    {return (ResourceTypes.size() > index) ? ResourceTypes[index].BoardInfo: 
    		                                 BOARD_DATABASE::GetInstance().NullBoardInfo;}

	// Return the resource type count.
	unsigned GetResourceTypeCount() const 
    {return ResourceTypes.size();}                        

	// Translate the name into the slot-channel format. Returns NULL if the name is not
    // recognized. 
	virtual const char* Translate(const char* name) 
    {
    	char *pbuffer = Buffer;
        // Transfer the @ character:
    	if (*name == '@')
        	*pbuffer++ = *name++;

        // Read the prefix if it's there and compare it:
		const char *poldprefix = OldPrefix.c_str();
    	if (!isdigit(*name))
        {
            while (*poldprefix && *name && *poldprefix == *name)
            {
                ++poldprefix;
                ++name;
            }
			// Skip an optional separator between the prefix and the instance: 
        	if (*name == '_') ++name;
                
            if (*poldprefix || !isdigit(*name))
            	return NULL;
        }
        else // Return if there has to be prefix but there isn't:
        	if (*poldprefix) return NULL; 
             
        // Now that we have confirmed the resource type name, let's figure out the slot:
        int instance;
        if (!sscanf(name, "%d", &instance))
        	return NULL;
        instance -= InstanceOffset;    
        int slotindex = instance / GetBoardInfo(0).ChannelNum;
        if (slotindex >= ValidSlotsNum)
        	return NULL;    
        
        // Find the board channel and slot:
        int channel = (instance % GetBoardInfo(0).ChannelNum) + InstanceOffset;
        int slot = ValidSlots[slotindex];
        
        // Find the suffix, if any:
        while (isdigit(*name)) 
        	++name;
            
        // Put the whole name together:    
        if (*name && *name != '_')
	        sprintf (pbuffer, "Slot%d.%s%d_%s", slot, 
    	    	NewPrefix.c_str(), channel, name);
        else        
	        sprintf (pbuffer, "Slot%d.%s%d%s", slot, 
    	    	NewPrefix.c_str(), channel, name);
                
        // Add a board to the board database:
        BOARD_DATABASE::GetInstance().AddBoard(slot, GetBoardInfo(0));
        return Buffer;
    }                        

	// Return board info valid for the given channel and resource type.
    virtual const BOARD_DATABASE::BOARD_INFO& GetValidBoardInfo(const char* resource_type, unsigned channel) const 
    {
		channel -= InstanceOffset;
	    vector<RESOURCE_TYPE_INFO>::const_iterator iter;
    	for (iter = ResourceTypes.begin(); iter != ResourceTypes.end(); ++iter)
    		if (!strcmp((*iter).Name, resource_type) &&
                (*iter).BoardInfo.ChannelNum > channel)
        		return (*iter).BoardInfo;
        return BOARD_DATABASE::GetInstance().NullBoardInfo;        
    }                        
};

// Static member definition:
char RESOURCE_TRANSLATOR::Buffer[32];

// The resource translators for the selected tester type will be here: 
vector<RESOURCE_TRANSLATOR*> ResourceTranslators;

// This is a no-op translator for resources that stay as is, except that the
// prefix can be changed (e.g. add an underscore for instance separation)
class RESOURCE_TRANSLATOR_NOOP: public RESOURCE_TRANSLATOR
{
public:
	// Constructor. Note that the array of valid slots needs to be terminated with a 
    // negative value. 
	RESOURCE_TRANSLATOR_NOOP (const char* resource_type_name, 
    	const char* old_prefix, const char* new_prefix,
        const int instance_offset, const int* valid_slots, 
        const BOARD_DATABASE::BOARD_INFO& board_info):
    	RESOURCE_TRANSLATOR (resource_type_name, old_prefix, new_prefix, 
        					 instance_offset, valid_slots, board_info) {}

	// Translate the name into the slot-channel format. Returns NULL if the name is not
    // recognized. 
	virtual const char* Translate(const char* name) 
    {
    	char *pbuffer = Buffer;
        // Transfer the @ character:
    	if (*name == '@')
        	*pbuffer++ = *name++;

        // Read the prefix and compare it:
		const char *poldprefix = OldPrefix.c_str();
        while (*poldprefix && *name && *poldprefix == *name)
        {
            ++poldprefix;
            ++name;
        }
		
        // Skip an optional separator between the prefix and the instance: 
        if (*name == '_') ++name;
                
        if (*poldprefix || (*name && !isdigit(*name)))
            return NULL;
        
        // Handle the GND pin with no instances.
        // GND resources with and without instances do exist.
        if (!*name) 
        {
	        sprintf (pbuffer, "%s", OldPrefix.c_str());
        	return Buffer;
        }    
             
        // Now that we have confirmed the resource type name, let's figure out the instance:
        int instance;
        if (!sscanf(name, "%d", &instance))
        	return NULL;

        // Find the suffix, if any:
        while (isdigit(*name)) 
        	++name;
            
        // Put the whole name together:    
        if (*name && *name != '_')
	        sprintf (pbuffer, "%s%d_%s", NewPrefix.c_str(), instance, name);
        else        
	        sprintf (pbuffer, "%s%d%s", NewPrefix.c_str(), instance, name);
        return Buffer;
    }                        
};


// This is an RF resource translator. The odd channels are in the first brick
// and the even resources are in the second brick.
class RESOURCE_TRANSLATOR_RF: public RESOURCE_TRANSLATOR
{
	// Brick slots:
    int OddBrickSlot, EvenBrickSlot;
    
public:
	// Constructor. Note that the array of valid slots needs to be terminated with a 
    // negative value. 
	RESOURCE_TRANSLATOR_RF (const char* resource_type_name, 
    					 const char* old_prefix, const char* new_prefix, 
                         const int instance_offset,
                         const int odd_brick_slot, const int even_brick_slot,
                         const BOARD_DATABASE::BOARD_INFO& board_info):
    	RESOURCE_TRANSLATOR (resource_type_name, old_prefix, new_prefix, 
        				 instance_offset, NULL, board_info),
                         OddBrickSlot(odd_brick_slot), 
                         EvenBrickSlot (even_brick_slot) {}

	// Translate the name into the slot-channel format. Returns NULL if the name is not
    // recognized. 
	virtual const char* Translate(const char* name) 
    {
    	char *pbuffer = Buffer;
        // Transfer the @ character:
    	if (*name == '@')
        	*pbuffer++ = *name++;

        // Read the prefix if it's there and compare it:
		const char *poldprefix = OldPrefix.c_str();
        while (*poldprefix && *name && *poldprefix == *name)
        {
            ++poldprefix;
            ++name;
        }
        if (*poldprefix || !isdigit(*name))
        	return NULL;
             
        // Now that we have confirmed the resource type name, let's figure out the slot:
        int instance;
        if (!sscanf(name, "%d", &instance))
        	return NULL;
        int slot = (instance % 2) ? OddBrickSlot: EvenBrickSlot;

        // Put the whole name together:    
	    sprintf (pbuffer, "Slot%d.%s%d", slot, NewPrefix.c_str(), instance);

        // Add a board to the board database:
        BOARD_DATABASE::GetInstance().AddBoard(slot, GetBoardInfo(0));
        return Buffer;
    }                        

	// Return board info valid for the given channel and resource type.
    virtual const BOARD_DATABASE::BOARD_INFO& GetValidBoardInfo(const char* resource_type, unsigned channel) const 
    {
	    vector<RESOURCE_TYPE_INFO>::const_iterator iter;
    	for (iter = ResourceTypes.begin(); iter != ResourceTypes.end(); ++iter)
    		if (!strcmp((*iter).Name, resource_type))
        		return (*iter).BoardInfo;
        return BOARD_DATABASE::GetInstance().NullBoardInfo;        
    }                        
};

// This is the translator for X series digital resources (FX1, FX2, FXHV).
// FXHS is handles separately since it has a prefix.
class RESOURCE_TRANSLATOR_XDP: public RESOURCE_TRANSLATOR
{
public:
	// Constructor. Note that the array of valid slots needs to be terminated with a 
    // negative value. 
	RESOURCE_TRANSLATOR_XDP (const char* resource_type_name, 
    					 const char* old_prefix, const char* new_prefix, 
                         const int instance_offset, const int* valid_slots, 
                         const BOARD_DATABASE::BOARD_INFO& board_info):
    	RESOURCE_TRANSLATOR (resource_type_name, old_prefix, new_prefix, 
        				 instance_offset, valid_slots, board_info) 
        {
        	AddResourceType("FX1",  BOARD_DATABASE::BOARD_INFO("TH_PECFX",  "974-1008-04-?-?", 16, "ovi", true, BOARD_DATABASE::SW_ALL));
        	AddResourceType("FX2",  BOARD_DATABASE::BOARD_INFO("TH_PECFX2", "974-1061-00-?-?", 32, "ovi", true, BOARD_DATABASE::SW_ALL));
        	AddResourceType("FXHV", BOARD_DATABASE::BOARD_INFO("TH_PECHV",  "974-1062-00-?-?", 16, "ovi", true, BOARD_DATABASE::SW_ALL));
        }

	// Translate the name into the slot-channel format. Returns NULL if the name is not
    // recognized. 
	virtual const char* Translate(const char* name) 
    {
    	char *pbuffer = Buffer;
        // Transfer the @ character:
    	if (*name == '@')
        	*pbuffer++ = *name++;

        // Should be no prefix:
    	if (!isdigit(*name))
        	return NULL;
             
        // Now that we have confirmed the resource type name, let's figure out the slot:
        int instance;
        if (!sscanf(name, "%d", &instance))
        	return NULL;
        int slotindex = instance / 16;
        if (slotindex >= ValidSlotsNum)
        	return NULL;    
        
        // Find the board channel and channel:
        int channel = (instance % 16) + ((instance > 511) ? 16: 0);
        int slot = ValidSlots[slotindex];
        
        // Put the whole name together:    
	    sprintf (pbuffer, "Slot%d.%s%d", slot, 
    	    	NewPrefix.c_str(), channel);

        // Add a board to the board database. 
        // FX1 is at index 0, FX2 is at 1 
	    BOARD_DATABASE::GetInstance().AddBoard(slot, GetBoardInfo((instance > 511)? 1 : 0)); 
        return Buffer;
    }                        
};

// This is an X series ABUS resource translator. 
// The old format is ABUSCnLm.
class RESOURCE_TRANSLATOR_XABUS: public RESOURCE_TRANSLATOR
{
public:
	// Constructor. Note that the array of valid slots needs to be terminated with a 
    // negative value. 
	RESOURCE_TRANSLATOR_XABUS (const char* resource_type_name, 
    					 const char* old_prefix, const char* new_prefix, 
                         const int instance_offset, const int* valid_slots,
                         const BOARD_DATABASE::BOARD_INFO& board_info):
    	RESOURCE_TRANSLATOR (resource_type_name, old_prefix, new_prefix, 
        				 instance_offset, valid_slots, board_info) {}

	// Translate the name into the slot-channel format. Returns NULL if the name is not
    // recognized. 
	virtual const char* Translate(const char* name) 
    {
    	char *pbuffer = Buffer;
        // Transfer the @ character:
    	if (*name == '@')
        	*pbuffer++ = *name++;

        // Read the prefix if it's there and compare it:
		const char *poldprefix = OldPrefix.c_str();
        while (*poldprefix && *name && *poldprefix == *name)
        {
            ++poldprefix;
            ++name;
        }
        if (*poldprefix || !isdigit(*name))
        	return NULL;
             
        // Now that we have confirmed the resource type name, let's figure out the slot:
        int slotindex;
        if (!sscanf(name, "%d", &slotindex))
        	return NULL;
        if (--slotindex >= ValidSlotsNum)
        	return NULL;    

        // Let's figure out the channel:
        if (!*++name || !*++name) // skip cage and "C"
        	return NULL;
        int channel;
        if (!sscanf(name, "%d", &channel))
        	return NULL;

        // Put the whole name together:    
	    sprintf (pbuffer, "Slot%d.%s%d", ValidSlots[slotindex], 
    	    	NewPrefix.c_str(), channel);
        return Buffer;
    }                        
};


// DMD slots except for the DIBU:
int DMDInstrSlots[] = {0,1,2,3,4,5,6,7,8,  10,11,12,13,14,15,16,17,18,  20,21,22,23,24,25,26,27,28, -1};

// DMD slots for the DIBU:
int DMDDIBUSlots[] = {9, 19, 29, -1};

// DMD slots for RFNH:
int DMDRFNHSlots[] = {216, 217, -1};

// DMDx slots: Buckets 0, 1 and 2.
int DMDxSlots[] = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,     32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,
                   64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81, -1};

// DMDx slots for RFNH:
int DMDxRFNHSlots[] = {216, 217, -1};

// DMDx/DMD slots for DMM:
int DMDxDMMSlots[] = {208, 210, 212, 209, 211, 213, -1};

void CreateDMDResourceTranslators()
// Create the resource translators for the DMD instruments:
{
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DPIN96"   , ""         , "DP_"  , 0, DMDInstrSlots, BOARD_DATABASE::BOARD_INFO("DMD_DD1096_64", "671-7419-50-?-?", 96)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("HDVI"     , "HDVI"     , "VI_"  , 1, DMDInstrSlots, BOARD_DATABASE::BOARD_INFO("DMD_HDVI"     , "671-7642-00-?-?", 72)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("VIS16"    , "VIS16_"   , "VI_"  , 1, DMDInstrSlots, BOARD_DATABASE::BOARD_INFO("DMD_VIS16"    , "672-6194-06-?-?", 16)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DPS16"    , "DPS16_"   , "VI_"  , 1, DMDInstrSlots, BOARD_DATABASE::BOARD_INFO("DMD_DPS16"    , "672-6136-06-?-?", 16)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("AWGMW"    , "AWGMW"    , "AWG_" , 1, DMDInstrSlots, BOARD_DATABASE::BOARD_INFO("DMD_MULTIWAVE", "671-7540-30-?-?",  4)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIGMW"    , "DIGMW"    , "DIG_" , 1, DMDInstrSlots, BOARD_DATABASE::BOARD_INFO("DMD_MULTIWAVE", "671-7540-30-?-?",  4)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUCBIT" , "DIBUCBIT" , "CBIT_", 1, DMDDIBUSlots , BOARD_DATABASE::BOARD_INFO("DMD_DIBU"     , "671-7045-09-?-?", 64)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUP5V"  , "DIBUP5V"  , "P5V_" , 1, DMDDIBUSlots , BOARD_DATABASE::BOARD_INFO("DMD_DIBU"     , "671-7045-09-?-?",  1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUN5V"  , "DIBUN5V"  , "N5V_" , 1, DMDDIBUSlots , BOARD_DATABASE::BOARD_INFO("DMD_DIBU"     , "671-7045-09-?-?",  1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUR5V"  , "DIBUR5V"  , "R5V_" , 1, DMDDIBUSlots , BOARD_DATABASE::BOARD_INFO("DMD_DIBU"     , "671-7045-09-?-?",  1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUP12V" , "DIBUP12V" , "P12V_", 1, DMDDIBUSlots , BOARD_DATABASE::BOARD_INFO("DMD_DIBU"     , "671-7045-09-?-?",  1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUF24V" , "DIBUF24V" , "F24V_", 1, DMDDIBUSlots , BOARD_DATABASE::BOARD_INFO("DMD_DIBU"     , "671-7045-09-?-?",  1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUSPI"  , "DIBUSPI"  , "SPI_" , 1, DMDDIBUSlots , BOARD_DATABASE::BOARD_INFO("DMD_DIBU"     , "671-7045-09-?-?",  1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUI2C"  , "DIBUI2C"  , "I2C_" , 1, DMDDIBUSlots , BOARD_DATABASE::BOARD_INFO("DMD_DIBU"     , "671-7045-09-?-?",  1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUCAL"  , "DIBUCAL"  , "CAL_" , 1, DMDDIBUSlots , BOARD_DATABASE::BOARD_INFO("DMD_DIBU"     , "671-7045-09-?-?",  1)));

  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("RFNH"     , "RFNH"     , "RF_"  , 1, DMDRFNHSlots , BOARD_DATABASE::BOARD_INFO("NIGHTHAWK"    , "979-1455-02-?-?",  4)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("AWGNH"    , "AWGNH"    , "AWG_" , 1, DMDRFNHSlots , BOARD_DATABASE::BOARD_INFO("NIGHTHAWK"    , "979-1455-02-?-?",  2)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIGNH"    , "DIGNH"    , "DIG_" , 1, DMDRFNHSlots , BOARD_DATABASE::BOARD_INFO("NIGHTHAWK"    , "979-1455-02-?-?",  2)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("RFNHCLK"  , "RFNHCLK"  , "CLK_" , 1, DMDRFNHSlots , BOARD_DATABASE::BOARD_INFO("NIGHTHAWK"    , "979-1455-02-?-?",  1)));

  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DMM34401A", "DMM34401A", "DMM_" , 1, DMDxDMMSlots , BOARD_DATABASE::BOARD_INFO("HP34401A"     , "610-0042-00-?-?",  1, "ovi", false, BOARD_DATABASE::SW_UNISON)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DMM34461A", "DMM34461A", "DMM_" , 1, DMDxDMMSlots , BOARD_DATABASE::BOARD_INFO("HP34461A"     , "118-8375-00-?-?",  1, "ovi", false, BOARD_DATABASE::SW_UNISON)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DMM3458A" , "DMM3458A" , "DMM_" , 1, DMDxDMMSlots , BOARD_DATABASE::BOARD_INFO("HP3458A"      , "874-5193-00-?-?",  1, "ovi", false, BOARD_DATABASE::SW_UNISON)));

  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("CBIT"      , "CBIT"      , "CBIT_"      , 1, NULL, BOARD_DATABASE::BOARD_INFO()));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("SYSTRIGIN" , "SYSTRIGIN" , "SYSTRIGIN_" , 1, NULL, BOARD_DATABASE::BOARD_INFO()));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("SYSTRIGOUT", "SYSTRIGOUT", "SYSTRIGOUT_", 1, NULL, BOARD_DATABASE::BOARD_INFO()));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("GND"       , "GND"       , "GND_"       , 1, NULL, BOARD_DATABASE::BOARD_INFO()));
}

void CreateDMDxResourceTranslators()
// Create the resource translators for the DMDx instruments:
{
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DPIN96", "", "DP_", 0, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_DD1096_64", "982-7419-10-?-?", 96)));

  // More native instruments for simulator generation:
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("MP1"       , "DP_"        , "DP_"        , 0, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_MP1"     , "979-1469-00-?-?",   7))); // 7 ports
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("GX1"       , "DP_"        , "DP_"        , 0, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_GX1"     , "979-1597-00-?-?", 192)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("PMVIx"     , "VI_"        , "VI_"        , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_PMVIx"   , "979-1534-00-?-?",  72)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("PMVIxCBIT" , "CBIT_"      , "CBIT_"      , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_PMVIx"   , "979-1534-00-?-?",  72)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("DPS1"      , "VI_"        , "VI_"        , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_DPS1x"   , "979-1652-00-?-?",  16)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("DPS1d"     , "VI_"        , "VI_"        , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_DPS1x"   , "979-1652-00-?-?",  16)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("DPS1CBIT"  , "CBIT_"      , "CBIT_"      , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_DPS1x"   , "979-1652-00-?-?",  16)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("AT1x"      , "VI_"        , "VI_"        , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_AT1x"    , "979-1697-00-?-?",  64)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("HVVI"      , "VI_"        , "VI_"        , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_HVVI"    , "979-1565-00-?-?",  48)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("QFVI"      , "VI_"        , "VI_"        , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_QFVI"    , "979-1562-00-?-?",  96)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("FPVI"      , "VI_"        , "VI_"        , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_FPVI"    , "979-2034-00-?-?",  96))); // numBoardRsrcs=96=8Chan*12ports
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("QTMU"      , "TMU_"       , "TMU_"       , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_QTMP"    , "979-1568-00-?-?",  72)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("PD1"       , "VI_"        , "VI_"        , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_PD1x"    , "979-1633-00-?-?", 320)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("PD2"       , "VI_"        , "VI_"        , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_PD2x"    , "979-1654-00-?-?", 320)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("PD3x"      , "VI_"        , "VI_"        , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_PD3x"    , "979-1816-00-?-?", 320)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("DCTMDC_MTX", "DCTMDC_MTX_", "DCTMDC_MTX_", 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_DCTM"    , "979-1571-00-?-?",  80)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("DCTMAC_MTX", "DCTMAC_MTX_", "DCTMAC_MTX_", 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_DCTM"    , "979-1571-00-?-?",  80)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("VI1"       , "VI_"        , "VI_"        , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_VI1x"    , "979-1708-00-?-?",  16)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("VI100"     , "VI_"        , "VI_"        , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_VI100_32", "979-1854-02-?-?",  32)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("VI100_16"  , "VI_"        , "VI_"        , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_VI100_16", "979-1855-05-?-?",  16)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("VI100_32"  , "VI_"        , "VI_"        , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_VI100_32", "979-1854-02-?-?",  32)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("HCVI"      , "VI_"        , "VI_"        , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_HCVI"    , "979-2046-00-?-?",   8)));

  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("HDVI"     , "HDVI"     , "VI_"  , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_HDVI",      "982-7642-00-?-?",  72)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("VIS16"    , "VIS16_"   , "VI_"  , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_VIS16",     "982-6194-00-?-?",  16)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DPS16"    , "DPS16_"   , "VI_"  , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_DPS16",     "982-6136-00-?-?",  16)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("AWGMW"    , "AWGMW"    , "AWG_" , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_MULTIWAVE", "982-7540-00-?-?",   4)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIGMW"    , "DIGMW"    , "DIG_" , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_MULTIWAVE", "982-7540-00-?-?",   4)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("AWGPRISM" , "AWG_"     , "AWG_" , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_PRISM",     "979-1777-01-?-?",   8)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIGPRISM" , "DIG_"     , "DIG_" , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_PRISM",     "979-1777-01-?-?",   8)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("AWGHSB"   , "AWGHSB"   , "AWG_" , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_SWGHSB",    "982-1157-00-?-?",   2)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SWGHSB"   , "SWGHSB"   , "AWG_" , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_SWGHSB",    "982-1157-00-?-?",   2)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIGHSB"   , "DIGHSB"   , "DIG_" , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_DIGHSB",    "982-1004-00-?-?",   2)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SDUCBIT"  , "SDUCBIT"  , "CBIT_", 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_SDU",       "979-1300-00-?-?", 128)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SDUP5V"   , "SDUP5V"   , "P5V_" , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_SDU",       "979-1300-00-?-?",   1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SDUN5V"   , "SDUN5V"   , "N5V_" , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_SDU",       "979-1300-00-?-?",   1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SDUR5V"   , "SDUR5V"   , "R5V_" , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_SDU",       "979-1300-00-?-?",   1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SDUP12V"  , "SDUP12V"  , "P12V_", 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_SDU",       "979-1300-00-?-?",   1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SDUP15V"  , "SDUP15V"  , "P15V_", 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_SDU",       "979-1300-00-?-?",   1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SDUN15V"  , "SDUN15V"  , "N15V_", 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_SDU",       "979-1300-00-?-?",   1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SDUP48V"  , "SDUP48V"  , "P48V_", 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_SDU",       "979-1300-00-?-?",   1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SDUIO"    , "SDUIO"    , "IO_"  , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_SDU",       "979-1300-00-?-?",   1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SDUSPI"   , "SDUSPI"   , "SPI_" , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_SDU",       "979-1300-00-?-?",   1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SDUI2C"   , "SDUI2C"   , "I2C_" , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_SDU",       "979-1300-00-?-?",   1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SDUCAL"   , "SDUCAL"   , "CAL_" , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_SDU",       "979-1300-00-?-?",   1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SDUABUS"  , "SDUABUS"  , "ABUS_", 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_SDU",       "979-1300-00-?-?",   4)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SDUSYNC"  , "SDUSYNC"  , "SYNC_", 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_SDU",       "979-1300-00-?-?",   2)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("HSIO"     , "HSIOTX"   , "TX_"  , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_HSIO",      "979-1363-00-?-?",   8)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("HSIO"     , "HSIORX"   , "RX_"  , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_HSIO",      "979-1363-00-?-?",   8)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("HSI2x"    , "TX_"      , "TX_"  , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_HSI2x",     "979-1760-00-?-?",  32)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("HSI2x"    , "RX_"      , "RX_"  , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_HSI2x",     "979-1760-00-?-?",  32)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("HSI1x"    , "TX_"      , "TX_"  , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_HSI1x",     "969-1720-00-?-?",  32)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("HSI1x"    , "RX_"      , "RX_"  , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_HSI1x",     "969-1720-00-?-?",  32)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("AWGHSBCLK", "AWGHSBCLK", "CLK_" , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_SWGHSB",    "982-1157-00-?-?",   1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SWGHSBCLK", "SWGHSBCLK", "CLK_" , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_SWGHSB",    "982-1157-00-?-?",   1)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIGHSBCLK", "DIGHSBCLK", "CLK_" , 1, DMDxSlots, BOARD_DATABASE::BOARD_INFO("PHX_DIGHSB",    "982-1004-00-?-?",   1)));

  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("RFNH"     , "RFNH"     , "RF_"  , 1, DMDxRFNHSlots, BOARD_DATABASE::BOARD_INFO("NIGHTHAWK", "979-1455-02-?-?",   4)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("AWGNH"    , "AWGNH"    , "AWG_" , 1, DMDxRFNHSlots, BOARD_DATABASE::BOARD_INFO("NIGHTHAWK", "979-1455-02-?-?",   2)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIGNH"    , "DIGNH"    , "DIG_" , 1, DMDxRFNHSlots, BOARD_DATABASE::BOARD_INFO("NIGHTHAWK", "979-1455-02-?-?",   2)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("RFNHCLK"  , "RFNHCLK"  , "CLK_" , 1, DMDxRFNHSlots, BOARD_DATABASE::BOARD_INFO("NIGHTHAWK", "979-1455-02-?-?",   1)));

  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_RF("RF32"  , "RF32_"    , "RF_"  , 1, 20, 21,       BOARD_DATABASE::BOARD_INFO("RF32_BRICK", "979-1259-50-?-?",  16)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_RF("RED_DRAGON", "RF_"  , "RF_"  , 1, 20, 21,       BOARD_DATABASE::BOARD_INFO("RED_DRAGON", "979-1748-00-?-?",  16)));

  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DMM34401A", "DMM34401A", "DMM_" , 1, DMDxDMMSlots, BOARD_DATABASE::BOARD_INFO("HP34401A",   "610-0042-00-?-?",   1, "ovi", false, BOARD_DATABASE::SW_UNISON)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DMM34461A", "DMM34461A", "DMM_" , 1, DMDxDMMSlots, BOARD_DATABASE::BOARD_INFO("HP34461A",   "118-8375-00-?-?",   1, "ovi", false, BOARD_DATABASE::SW_UNISON)));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DMM3458A" , "DMM3458A" , "DMM_" , 1, DMDxDMMSlots, BOARD_DATABASE::BOARD_INFO("HP3458A",    "874-5193-00-?-?",   1, "ovi", false, BOARD_DATABASE::SW_UNISON)));

  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("CBIT"      , "CBIT"      , "CBIT_"      , 1, NULL, BOARD_DATABASE::BOARD_INFO()));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("SYSTRIGIN" , "SYSTRIGIN" , "SYSTRIGIN_" , 1, NULL, BOARD_DATABASE::BOARD_INFO()));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("SYSTRIGOUT", "SYSTRIGOUT", "SYSTRIGOUT_", 1, NULL, BOARD_DATABASE::BOARD_INFO()));
  ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("GND"       , "GND"       , "GND_"       , 1, NULL, BOARD_DATABASE::BOARD_INFO()));
}

// EX slots:
int EXOVISlots[] 	= {2,3,4,5,6,7,8,14,  		34,35,36,37,38,39,40,46,	66,67,68,69,70,71,72,78,  	98,99,100,101,102,103,104,110,  	9,10,11,12,13,15,16,17,18,19,20,21,		41,42,43,44,45,47,48,49,50,51,52,53,	73,74,75,76,77,79,80,81,82,83,84,85,	105,106,107,108,109,111,112,113,114,115,116,117, 	-1};
int EXVI16Slots[] 	= {8,7,6,5,13,21,14,20,  	40,39,38,37,45,53,46,52,  	72,71,70,69,77,85,78,84,	104,103,102,101,109,117,110,116,  	4,3,9,10,11,12,                       	36,35,41,42,43,44,                   	68,67,73,74,75,76,                    	100,99,105,106,107,108,                       		15,16,17,18,19,		47,48,49,50,51,    79,80,81,82,83,	111,112,113,114,115, -1};
int EXHVVISlots[] 	= {6,5,4,3,9,10,11,12,   	38,37,36,35,41,42,43,44,   	70,69,68,67,73,74,75,76,  	102,101,100,99,105,106,107,108, -1};
int EXQFVISlots[] 	= {8,7,6,5,4,3,10,11,   	40,39,38,37,36,35,42,43,   	72,71,70,69,68,67,74,75,  	104,103,102,101,100,99,106,107,   	9,12,41,44,73,76,105,108, -1};
int EXVS1KSlots[] 	= {8,7,6,5,4,3,9,10,11,12,13,14,15,19,20,21,  40,39,38,37,36,35,41,42,43,44,45,46,47,51,52,53,  72,71,70,69,68,67,73,74,75,76,77,78,79,83,84,85,  104,103,102,101,100,99,105,106,107,108,109,110,111,115,116,117, -1};
int EXDCTMSlots[] 	= {3,4,5,6,7,8,9,10,11,12,13,14,15,19,20,21,  35,36,37,38,39,40,41,42,43,44,45,46,47,51,52,53,  67,68,69,70,71,72,73,74,75,76,77,78,79,83,84,85,  99,100,101,102,103,104,105,106,107,108,109,110,111,115,116,117, -1};
int EXDIGHSBSlots[] = {12,11,21,13,10,9,    	44,43,53,45,42,41,         	76,75,85,77,74,73,        	108,107,117,109,106,105, -1};
int EXAWGHSBSlots[] = {9,10,13,21,11,12,       	41,42,45,53,43,44,         	73,74,77,85,75,76,        	105,106,109,117,107,108, -1};
int EXDIGHRSlots[] 	= {12,11,21,13,10,9,    	44,43,53,45,42,41,         	76,75,85,77,74,73,        	108,107,117,109,106,105, 	6,5,38,37,70,69, 	102,101, -1};
int EXAWGHRSlots[] 	= {9,10,13,21,11,12,       	41,42,45,53,43,44,         	73,74,77,85,75,76,        	105,106,109,117,107,108, 	5,6,37,38,69,70,	101,102, -1};
int EXHSIOSlots[] 	= {13,21,                   45,53,                     	77,85,                     	109,117, -1};
int EXTMBDSlots[] 	= {17,                   	49,                     	81,                     	113, -1};
int EXDPSlots[] 	= {16,18,15,19,14,20,13,21,	48,50,47,51,46,52,45,53, 	80,82,79,83,78,84,77,85,  	112,114,111,115,110,116,109,117,  	16,18,15,19,14,20,13,21,               	48,50,47,51,46,52,45,53,              	80,82,79,83,78,84,77,85,             	112,114,111,115,110,116,109,117, -1};
int EXFXHSSlots[] 	= {16,18,15,19,14,20,13,21,	48,50,47,51,46,52,45,53, 	80,82,79,83,78,84,77,85,  	112,114,111,115,110,116,109,117, -1};
int EXSSBASlots[] 	= {1,33,65,97, -1};
int EXQTMUSlots[] 	= {9,10,11,12,13,21,       	41,42,43,44,45,53,         	73,74,75,76,77,85,        	105,106,107,108,109,117,           	5,6,                                 	37,38,                               	69,70,                               	101,102, -1};
int EXPPVISlots[] 	= {8,7,6,5,4,3,10,11,   	40,39,38,37,36,35,42,43,   	72,71,70,69,68,67,74,75,  	104,103,102,101,100,99,106,107, -1};

// X slots for DMM:
int XDMMSlots[] 	= {208, 210, 212, 209, 211, 213, 214, -1};

// X slots for RFNH:
int XRFNHSlots[] = {216, 217, -1};

void CreateEXResourceTranslators()
// Creates the resource translators for the EX instruments:
{
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_XDP(NULL,		"",    		"DP_", 	  0, EXDPSlots, BOARD_DATABASE::BOARD_INFO())); // boards added in this translator    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("OVI", 		"OVI", 		"VI_", 	  1, EXOVISlots, BOARD_DATABASE::BOARD_INFO("OCTAL_VI",     "974-122-00-?-?",   8, "ovi"   )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("HCOVI", 		"HCOVI",	"VI_", 	  1, EXOVISlots, BOARD_DATABASE::BOARD_INFO("HCOVI",        "974-1014-00-?-?",  8, "hcovi" )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("PADPS1",		"PADPS1",	"VI_", 	  1, EXOVISlots, BOARD_DATABASE::BOARD_INFO("PADPS1",       "974-1647-00-?-?",  4, "ovi" )));
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("VI16", 		"VI16_", 	"VI_", 	  1, EXVI16Slots, BOARD_DATABASE::BOARD_INFO("HEX_VI",      "974-230-00-?-?",  16, "ovi"   )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("VI16B", 		"VI16B",	"VI_", 	  1, EXVI16Slots, BOARD_DATABASE::BOARD_INFO("HEX_VIB",     "974-1025-00-?-?", 16, "ovi"   )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("HVVI", 		"HVVI",		"VI_", 	  1, EXHVVISlots, BOARD_DATABASE::BOARD_INFO("HVVI",        "974-259-00-?-?",   8, "hvvi"  )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("QFVI", 		"QFVI",		"VI_", 	  1, EXQFVISlots, BOARD_DATABASE::BOARD_INFO("QFVI",        "974-1073-00-?-?",  4, "qfvi"  )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("VS1K", 		"VS1K",		"VI_", 	  1, EXVS1KSlots, BOARD_DATABASE::BOARD_INFO("VS1K",        "974-1309-00-?-?",  8, "ovi"   )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DCTM", 		"DCTM_",	"DCTM_",  1, EXDCTMSlots, BOARD_DATABASE::BOARD_INFO("DCTM",        "974-1123-01-?-?",  4, "dctm"  )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("AWGHSB",   	"AWGHSB", 	"AWG_",   1, EXAWGHSBSlots, BOARD_DATABASE::BOARD_INFO("AWGHSB",    "974-1005-03-?-?",  2, "awghsb")));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SWGHSB",   	"SWGHSB", 	"AWG_",   1, EXAWGHSBSlots, BOARD_DATABASE::BOARD_INFO("SWGHSB",    "974-1157-00-?-?",  2, "awghsb")));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIGHSB",   	"DIGHSB", 	"DIG_",   1, EXDIGHSBSlots, BOARD_DATABASE::BOARD_INFO("DIGHSB",    "974-1004-03-?-?",  2, "dighsb")));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("AWGHR",   	"AWGHR", 	"AWG_",   1, EXAWGHRSlots, BOARD_DATABASE::BOARD_INFO("AWGHR",      "974-239-00-?-?",   2, "awghr" )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIGHR",   	"DIGHR", 	"DIG_",   1, EXDIGHRSlots, BOARD_DATABASE::BOARD_INFO("DIGHR",      "974-240-00-?-?",   2, "dighr" )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("HSIO",   	"HSIOTX", 	"TX_",    1, EXHSIOSlots, BOARD_DATABASE::BOARD_INFO("HSIO",        "974-1253-00-?-?",  8, "ovi"   )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("HSIO",   	"HSIORX", 	"RX_",    1, EXHSIOSlots, BOARD_DATABASE::BOARD_INFO("HSIO",        "974-1253-00-?-?",  8, "ovi"   )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("OVICBIT", 	"OVICBIT", 	"CBIT_",  1, EXOVISlots, BOARD_DATABASE::BOARD_INFO("OCTAL_VI",     "974-122-00-?-?",   8, "ovi"   )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("HCOVICBIT", 	"HCOVICBIT","CBIT_",  1, EXOVISlots, BOARD_DATABASE::BOARD_INFO("HCOVI",        "974-1014-00-?-?",  8, "hcovi" )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("FXCBIT", 	"FXCBIT",	"CBIT_",  1, EXTMBDSlots, BOARD_DATABASE::BOARD_INFO(NULL,          NULL,              16)));  // FX_TMBD board info is inserted by sim generator  
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("FXHS", 		"HS", 		"HS_", 	  0, EXFXHSSlots, BOARD_DATABASE::BOARD_INFO("TH_PECHS",    "974-1060-00-?-?", 16, "ovi"   )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("QTMU", 		"QTMU", 	"TMU_",   1, EXQTMUSlots, BOARD_DATABASE::BOARD_INFO("QTMU",        "974-1111-00-?-?",  4, "qtmu"  )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("FXTMU", 		"FXTMU", 	"TMU_",   1, EXTMBDSlots, BOARD_DATABASE::BOARD_INFO(NULL,          NULL,               1)));  // FX_TMBD board info is inserted by sim generator  
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("PPVI", 		"PPVI",		"VI_", 	  1, EXPPVISlots, BOARD_DATABASE::BOARD_INFO("POWER_VI",    "974-273-00-?-?",   2, "ovi"   )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("AWGHSBCLK",  "AWGHSBCLK","CLK_",   1, EXAWGHSBSlots, BOARD_DATABASE::BOARD_INFO("AWGHSB",    "974-1005-03-?-?",  1, "awghsb")));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SWGHSBCLK",  "SWGHSBCLK","CLK_",   1, EXAWGHSBSlots, BOARD_DATABASE::BOARD_INFO("SWGHSB",    "974-1157-00-?-?",  1, "awghsb")));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIGHSBCLK",  "DIGHSBCLK","CLK_",   1, EXDIGHSBSlots, BOARD_DATABASE::BOARD_INFO("DIGHSB",    "974-1004-03-?-?",  1, "dighsb")));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("AWGHRCLK",   "AWGHRCLK", "CLK_",   1, EXAWGHRSlots, BOARD_DATABASE::BOARD_INFO("AWGHR",      "974-239-00-?-?",   1, "awghr" )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIGHRCLK",   "DIGHRCLK", "CLK_",   1, EXDIGHRSlots, BOARD_DATABASE::BOARD_INFO("DIGHR",      "974-240-00-?-?",   1, "dighr" )));    

	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("RFNH",   	"RFNH",  	"RF_",    1, XRFNHSlots, BOARD_DATABASE::BOARD_INFO("NIGHTHAWK",    "979-1455-02-?-?",  4, "", true, BOARD_DATABASE::SW_UNISON)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("AWGNH",   	"AWGNH",  	"AWG_",   1, XRFNHSlots, BOARD_DATABASE::BOARD_INFO("NIGHTHAWK",    "979-1455-02-?-?",  2, "", true, BOARD_DATABASE::SW_UNISON)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIGNH",   	"DIGNH",  	"DIG_",   1, XRFNHSlots, BOARD_DATABASE::BOARD_INFO("NIGHTHAWK",    "979-1455-02-?-?",  2, "", true, BOARD_DATABASE::SW_UNISON)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("RFNHCLK",   	"RFNHCLK",  "CLK_",   1, XRFNHSlots, BOARD_DATABASE::BOARD_INFO("NIGHTHAWK",    "979-1455-02-?-?",  1, "", true, BOARD_DATABASE::SW_UNISON)));    

	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_RF       ("RF32",   		"RF32_", 	"RF_",     1, 228, 229, BOARD_DATABASE::BOARD_INFO("RF32_BRICK", 		"979-1259-50-?-?", 16, "", true, BOARD_DATABASE::SW_UNISON)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_RF       ("RF16",   		"RF16_", 	"RF_",     1, 228, 229, BOARD_DATABASE::BOARD_INFO("RF16D_4PORT_BRICK", "974-1138-04-?-?", 	8, "rf")));    

	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_XABUS    ("SSBAABUS",   	"ABUSC", 	"ABUS_",   1, EXSSBASlots, BOARD_DATABASE::BOARD_INFO(NULL, NULL, 4))); // SSBA board info is inserted by sim generator   
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR		   ("SSBAIO",   	"XIO", 		"IO_",     1, EXSSBASlots, BOARD_DATABASE::BOARD_INFO(NULL, NULL, 1))); // SSBA board info is inserted by sim generator   
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR		   ("SSBASYNC",   	"SSBASYNC", "SYNC_",   1, EXSSBASlots, BOARD_DATABASE::BOARD_INFO(NULL, NULL, 1))); // SSBA board info is inserted by sim generator   

	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR		   ("DMM34401A",  	"DMM34401A","DMM_",    1, XDMMSlots, BOARD_DATABASE::BOARD_INFO("HP34401A", 	"610-0042-00-?-?", 1, "ovi", false, BOARD_DATABASE::SW_UNISON)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR     ("DMM34461A",  "DMM34461A","DMM_",   1, XDMMSlots, BOARD_DATABASE::BOARD_INFO("HP34461A",      "118-8375-00-?-?",   1, "ovi", false, BOARD_DATABASE::SW_UNISON)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR		   ("DMM3458A",  	"DMM3458A", "DMM_",    1, XDMMSlots, BOARD_DATABASE::BOARD_INFO("HP3458A", 		"874-5193-00-?-?", 1, "ovi", false, BOARD_DATABASE::SW_UNISON)));    

	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("CBIT", 		 "CBIT", 	  "CBIT_", 		1, NULL, BOARD_DATABASE::BOARD_INFO()));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("DMMURV5",  	 "DMMURV5",   "DMMURV5_", 	1, NULL, BOARD_DATABASE::BOARD_INFO()));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("SYSTRIGIN",  "SYSTRIGIN", "SYSTRIGIN_", 1, NULL, BOARD_DATABASE::BOARD_INFO()));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("SYSTRIGOUT", "SYSTRIGOUT","SYSTRIGOUT_",1, NULL, BOARD_DATABASE::BOARD_INFO()));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("GND", 	     "GND", 	  "GND_", 		1, NULL, BOARD_DATABASE::BOARD_INFO()));    

	// Some AUTs were ported from DMD to X and have null pins with these resources:
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUP5V",   	"DIBUP5V", 	 "P5V_",  1, DMDDIBUSlots, BOARD_DATABASE::BOARD_INFO(NULL, NULL, 1)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUN5V",   	"DIBUN5V",   "N5V_",  1, DMDDIBUSlots, BOARD_DATABASE::BOARD_INFO(NULL, NULL, 1)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUR5V",   	"DIBUR5V", 	 "R5V_",  1, DMDDIBUSlots, BOARD_DATABASE::BOARD_INFO(NULL, NULL, 1)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUP12V",   "DIBUP12V",  "P12V_", 1, DMDDIBUSlots, BOARD_DATABASE::BOARD_INFO(NULL, NULL, 1)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUF24V",   "DIBUF24V",  "F24V_", 1, DMDDIBUSlots, BOARD_DATABASE::BOARD_INFO(NULL, NULL, 1)));    
}

// MX slots:
int MXOVISlots[] 	= {2,3,4,5,6,7,8,14,  		34,35,36,37,38,39,40,46,  	66,67,68,69,70,71,72,78,  	98,99,100,101,102,103,104,110,  	9,10,11,12,13,15,16,17,18,19,20,21,  	41,42,43,44,45,47,48,49,50,51,52,53,  	-1};
int MXVI16Slots[] 	= {8,7,6,5,13,21,14,20,  	40,39,38,37,45,53,46,52,  	72,71,70,69,77,85,78,84,	104,103,102,101,109,117,110,116,  	4,3,9,10,11,12,                       	36,35,41,42,43,44,						68,67,73,74,75,76,	100,99,105,106,107,108,		15,16,17,18,19,		47,48,49,50,51, -1};
int MXHVVISlots[] 	= {6,5,4,3,9,10,11,12,   	38,37,36,35,41,42,43,44, 	-1};
int MXQFVISlots[] 	= {8,7,6,5,4,3,10,11,   	40,39,38,37,36,35,42,43,   	72,71,70,69,68,67,74,75,  	104,103,102,101,100,99,106,107,   	9,12,41,44, -1};
int MXVS1KSlots[] 	= {8,7,6,5,4,3,9,10,11,12,13,14,15,19,20,21,  40,39,38,37,36,35,41,42,43,44,45,46,47,51,52,53, -1};
int MXDCTMSlots[] 	= {3,4,5,6,7,8,9,10,11,12,13,14,15,19,20,21,  35,36,37,38,39,40,41,42,43,44,45,46,47,51,52,53, -1};
int MXDIGHSBSlots[] = {12,11,21,13,10,9,    	44,43,53,45,42,41, -1};
int MXAWGHSBSlots[] = {9,10,13,21,11,12,       	41,42,45,53,43,44, -1};
int MXDIGHRSlots[] 	= {12,11,21,13,10,9,    	44,43,53,45,42,41,         	76,75,85,77,74,73,        	108,107,117,109,106,105, 	6,5,38,37, -1};
int MXAWGHRSlots[] 	= {9,10,13,21,11,12,       	41,42,45,53,43,44,         	73,74,77,85,75,76,        	105,106,109,117,107,108, 	5,6,37,38, -1};
int MXHSIOSlots[] 	= {13,21,                   45,53, -1};
int MXTMBDSlots[] 	= {17,                   	49, -1};
int MXDPSlots[] 	= {16,18,15,19,14,20,13,21,	48,50,47,51,46,52,45,53, 	80,82,79,83,78,84,77,85,  	112,114,111,115,110,116,109,117,  	16,18,15,19,14,20,13,21,               	48,50,47,51,46,52,45,53, -1};
int MXFXHSSlots[] 	= {16,18,15,19,14,20,13,21,	48,50,47,51,46,52,45,53, 	-1};
int MXSSBASlots[] 	= {1,33, -1};
int MXQTMUSlots[] 	= {9,10,11,12,13,21,       	41,42,43,44,45,53,         	73,74,75,76,77,85,        	105,106,107,108,109,117,           	5,6,                                 	37,38, -1};
int MXPPVISlots[] 	= {8,7,6,5,4,3,10,11,   	40,39,38,37,36,35,42,43,    -1};

void CreateMXResourceTranslators()
// Creates the resource translators for the MX instruments:
{
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_XDP(NULL,		"",    		"DP_", 	  0, MXDPSlots, BOARD_DATABASE::BOARD_INFO())); // boards added in this translator    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("OVI", 		"OVI", 		"VI_", 	  1, MXOVISlots, BOARD_DATABASE::BOARD_INFO("OCTAL_VI",     "974-122-00-?-?",   8, "ovi"   )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("HCOVI", 		"HCOVI",	"VI_", 	  1, MXOVISlots, BOARD_DATABASE::BOARD_INFO("HCOVI",        "974-1014-00-?-?",  8, "hcovi" )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("PADPS1",		"PADPS1",	"VI_", 	  1, MXOVISlots, BOARD_DATABASE::BOARD_INFO("PADPS1",       "974-1647-00-?-?",  4, "ovi" )));
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("VI16", 		"VI16_", 	"VI_", 	  1, MXVI16Slots, BOARD_DATABASE::BOARD_INFO("HEX_VI",      "974-230-00-?-?",  16, "ovi"   )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("VI16B", 		"VI16B",	"VI_", 	  1, MXVI16Slots, BOARD_DATABASE::BOARD_INFO("HEX_VIB",     "974-1025-00-?-?", 16, "ovi"   )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("HVVI", 		"HVVI",		"VI_", 	  1, MXHVVISlots, BOARD_DATABASE::BOARD_INFO("HVVI",        "974-259-00-?-?",   8, "hvvi"  )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("QFVI", 		"QFVI",		"VI_", 	  1, MXQFVISlots, BOARD_DATABASE::BOARD_INFO("QFVI",        "974-1073-00-?-?",  4, "qfvi"  )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("VS1K", 		"VS1K",		"VI_", 	  1, MXVS1KSlots, BOARD_DATABASE::BOARD_INFO("VS1K",        "974-1309-00-?-?",  8, "ovi"   )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DCTM", 		"DCTM_",	"DCTM_",  1, MXDCTMSlots, BOARD_DATABASE::BOARD_INFO("DCTM",        "974-1123-01-?-?",  4, "dctm"  )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("AWGHSB",   	"AWGHSB", 	"AWG_",   1, MXAWGHSBSlots, BOARD_DATABASE::BOARD_INFO("AWGHSB",    "974-1005-03-?-?",  2, "awghsb")));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SWGHSB",   	"SWGHSB", 	"AWG_",   1, MXAWGHSBSlots, BOARD_DATABASE::BOARD_INFO("SWGHSB",    "974-1157-00-?-?",  2, "awghsb")));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIGHSB",   	"DIGHSB", 	"DIG_",   1, MXDIGHSBSlots, BOARD_DATABASE::BOARD_INFO("DIGHSB",    "974-1004-03-?-?",  2, "dighsb")));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("AWGHR",   	"AWGHR", 	"AWG_",   1, MXAWGHRSlots, BOARD_DATABASE::BOARD_INFO("AWGHR",      "974-239-00-?-?",   2, "awghr" )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIGHR",   	"DIGHR", 	"DIG_",   1, MXDIGHRSlots, BOARD_DATABASE::BOARD_INFO("DIGHR",      "974-240-00-?-?",   2, "dighr" )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("HSIO",   	"HSIOTX", 	"TX_",    1, MXHSIOSlots, BOARD_DATABASE::BOARD_INFO("HSIO",        "974-1253-00-?-?",  8, "ovi"   )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("HSIO",   	"HSIORX", 	"RX_",    1, MXHSIOSlots, BOARD_DATABASE::BOARD_INFO("HSIO",        "974-1253-00-?-?",  8, "ovi"   )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("OVICBIT", 	"OVICBIT", 	"CBIT_",  1, MXOVISlots, BOARD_DATABASE::BOARD_INFO("OCTAL_VI",     "974-122-00-?-?",   8, "ovi"   )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("HCOVICBIT", 	"HCOVICBIT","CBIT_",  1, MXOVISlots, BOARD_DATABASE::BOARD_INFO("HCOVI",        "974-1014-00-?-?",  8, "hcovi" )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("FXCBIT", 	"FXCBIT",	"CBIT_",  1, MXTMBDSlots, BOARD_DATABASE::BOARD_INFO(NULL,          NULL,              16))); // FX_TMBD board info is inserted by sim generator     
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("FXHS", 		"HS", 		"HS_", 	  0, MXFXHSSlots, BOARD_DATABASE::BOARD_INFO("TH_PECHS",    "974-1060-00-?-?", 16, "ovi"   )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("QTMU", 		"QTMU", 	"TMU_",   1, MXQTMUSlots, BOARD_DATABASE::BOARD_INFO("QTMU",        "974-1111-00-?-?",  4, "qtmu"  )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("FXTMU", 		"FXTMU", 	"TMU_",   1, MXTMBDSlots, BOARD_DATABASE::BOARD_INFO(NULL,          NULL,               1))); // FX_TMBD board info is inserted by sim generator   
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("PPVI", 		"PPVI",		"VI_", 	  1, MXPPVISlots, BOARD_DATABASE::BOARD_INFO("POWER_VI",    "974-273-00-?-?",   2, "ovi"   )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("AWGHSBCLK",  "AWGHSBCLK","CLK_",   1, MXAWGHSBSlots, BOARD_DATABASE::BOARD_INFO("AWGHSB",    "974-1005-03-?-?",  1, "awghsb")));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("SWGHSBCLK",  "SWGHSBCLK","CLK_",   1, MXAWGHSBSlots, BOARD_DATABASE::BOARD_INFO("SWGHSB",    "974-1157-00-?-?",  1, "awghsb")));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIGHSBCLK",  "DIGHSBCLK","CLK_",   1, MXDIGHSBSlots, BOARD_DATABASE::BOARD_INFO("DIGHSB",    "974-1004-03-?-?",  1, "dighsb")));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("AWGHRCLK",   "AWGHRCLK", "CLK_",   1, MXAWGHRSlots, BOARD_DATABASE::BOARD_INFO("AWGHR",      "974-239-00-?-?",   1, "awghr" )));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIGHRCLK",   "DIGHRCLK", "CLK_",   1, MXDIGHRSlots, BOARD_DATABASE::BOARD_INFO("DIGHR",      "974-240-00-?-?",   1, "dighr" )));    

	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("RFNH",   	"RFNH",  	"RF_",    1, XRFNHSlots, BOARD_DATABASE::BOARD_INFO("NIGHTHAWK",    "979-1455-02-?-?",  4, "", true, BOARD_DATABASE::SW_UNISON)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("AWGNH",   	"AWGNH",  	"AWG_",   1, XRFNHSlots, BOARD_DATABASE::BOARD_INFO("NIGHTHAWK",    "979-1455-02-?-?",  2, "", true, BOARD_DATABASE::SW_UNISON)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIGNH",   	"DIGNH",  	"DIG_",   1, XRFNHSlots, BOARD_DATABASE::BOARD_INFO("NIGHTHAWK",    "979-1455-02-?-?",  2, "", true, BOARD_DATABASE::SW_UNISON)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("RFNHCLK",   	"RFNHCLK",  "CLK_",   1, XRFNHSlots, BOARD_DATABASE::BOARD_INFO("NIGHTHAWK",    "979-1455-02-?-?",  1, "", true, BOARD_DATABASE::SW_UNISON)));    

	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_RF	   ("RF32",   		"RF32_", 	"RF_",     1, 228, 229, BOARD_DATABASE::BOARD_INFO("RF32_BRICK", 		"979-1259-50-?-?", 16, "", true, BOARD_DATABASE::SW_UNISON)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_RF	   ("RF16",   		"RF16_", 	"RF_",     1, 228, 229, BOARD_DATABASE::BOARD_INFO("RF16D_4PORT_BRICK", "974-1138-04-?-?", 	8, "rf")));    

	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_XABUS    ("SSBAABUS",   	"ABUSC", 	"ABUS_",   1, MXSSBASlots, BOARD_DATABASE::BOARD_INFO(NULL, NULL, 4))); // SSBA board info is inserted by sim generator    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR		   ("SSBAIO",   	"XIO", 		"IO_",     1, MXSSBASlots, BOARD_DATABASE::BOARD_INFO(NULL, NULL, 1))); // SSBA board info is inserted by sim generator   
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR		   ("SSBASYNC",   	"SSBASYNC", "SYNC_",   1, MXSSBASlots, BOARD_DATABASE::BOARD_INFO(NULL, NULL, 1))); // SSBA board info is inserted by sim generator    

	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR		   ("DMM34401A",  	"DMM34401A","DMM_",    1, XDMMSlots, BOARD_DATABASE::BOARD_INFO("HP34401A",      "610-0042-00-?-?", 1, "ovi", false, BOARD_DATABASE::SW_UNISON)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR     ("DMM34461A",  "DMM34461A","DMM_",   1, XDMMSlots, BOARD_DATABASE::BOARD_INFO("HP34461A",      "118-8375-00-?-?",   1, "ovi", false, BOARD_DATABASE::SW_UNISON)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR		   ("DMM3458A",  	"DMM3458A", "DMM_",    1, XDMMSlots, BOARD_DATABASE::BOARD_INFO("HP3458A",       "874-5193-00-?-?", 1, "ovi", false, BOARD_DATABASE::SW_UNISON)));    

	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("CBIT", 		 "CBIT", 	  "CBIT_", 		1, NULL, BOARD_DATABASE::BOARD_INFO()));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("DMMURV5",  	 "DMMURV5",   "DMMURV5_", 	1, NULL, BOARD_DATABASE::BOARD_INFO()));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("SYSTRIGIN",  "SYSTRIGIN", "SYSTRIGIN_",	1, NULL, BOARD_DATABASE::BOARD_INFO()));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("SYSTRIGOUT", "SYSTRIGOUT","SYSTRIGOUT_",1, NULL, BOARD_DATABASE::BOARD_INFO()));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR_NOOP("GND", 	     "GND", 	  "GND_",		1, NULL, BOARD_DATABASE::BOARD_INFO()));    

	// Some AUTs were ported from DMD to X and have null pins with these resources:
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUP5V",   	"DIBUP5V", 	 "P5V_",  1, DMDDIBUSlots, BOARD_DATABASE::BOARD_INFO(NULL, NULL, 1)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUN5V",   	"DIBUN5V",   "N5V_",  1, DMDDIBUSlots, BOARD_DATABASE::BOARD_INFO(NULL, NULL, 1)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUR5V",   	"DIBUR5V", 	 "R5V_",  1, DMDDIBUSlots, BOARD_DATABASE::BOARD_INFO(NULL, NULL, 1)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUP12V",   "DIBUP12V",  "P12V_", 1, DMDDIBUSlots, BOARD_DATABASE::BOARD_INFO(NULL, NULL, 1)));    
	ResourceTranslators.push_back(new RESOURCE_TRANSLATOR("DIBUF24V",   "DIBUF24V",  "F24V_", 1, DMDDIBUSlots, BOARD_DATABASE::BOARD_INFO(NULL, NULL, 1)));    
}

void DeleteResourceTranslators()
// Delete the translators.
{
	vector<RESOURCE_TRANSLATOR*>::iterator iter;
    for (iter = ResourceTranslators.begin(); iter != ResourceTranslators.end(); ++iter)
  		delete *iter;
    ResourceTranslators.clear();    
}


// This is the base class for a UNA object:
class UNA_OBJECT
{
protected:
	// A pointer to the object parent 
    UNA_OBJECT* Parent;

	// The keyword for the object syntax:
    string Keyword;

	// Valid flag. True if the specified object has been found and loaded.
    bool Valid;

    // Pointers to the start and end of the object in the text buffer:
    const char *ActualStart, *ActualEnd;

	// Print tabs:
    void PrintTabs (FILE* output_file, int tabs)
    {for (;tabs; --tabs) fprintf (output_file, "\t");}

public:
	// The constructor of the child class will load the object and update the Valid flag and
    // ActualStart and ActualEnd.
	UNA_OBJECT(UNA_OBJECT* parent, const char* keyword): 
    	Parent(parent), Keyword(keyword), Valid(false) 
    {
#ifdef DEBUG_TIME 
		// Print the time from the previous UNA_OBJECT constructor
		cout << stop_timer()*1e6 << "us" << endl << Keyword << ": ";
        start_timer();
#endif   
    }

	virtual ~UNA_OBJECT() {};

  	// Get the parent object:
  	UNA_OBJECT* GetParent () {return Parent;} 

  	// Get the keyword:
  	const char * GetKeyword () {return Keyword.c_str();} 

	// Return true if the object has been found and loaded.
	bool IsValid() {return Valid;}

  	// Get the actual bounds of the object in the buffer if the object is valid:
  	const char * GetStart () {return ActualStart;} 
  	const char * GetEnd   () {return ActualEnd;} 

	// Translate the object keyword&data to the latest format if necessary.
    // Return 1 on success, 2 for warning, 0 otherwise.
    virtual int Translate () {return 1;}

	// Adds resources to the board database if applicable.
    // Return 1 on success, 2 for warning, 0 otherwise.
    virtual int AddToBoardDatabase () {return 1;}

	// Print a valid object. Return 1 on success, 0 on failure. 
    // Tabs indicates indentation. CR indicates carriage return after the output.
    virtual int Print (FILE* output_file, int tabs, bool cr) = 0;
};

// This object represents a text block.
class UNA_TEXT: public UNA_OBJECT
{
protected:
    string Text;

public:
	// Load the text:
	UNA_TEXT (UNA_OBJECT* parent, const char* keyword, 
    	const char* input_start, const char* input_end):
    	UNA_OBJECT(parent, keyword)
    {
		// Save the text:
        char pastendchar = input_end[1];
    	*(char*)(input_end+1) = 0;
        Text = input_start;
    	*(char*)(input_end+1) = pastendchar;
        Valid = true;
		ActualStart = input_start;
        ActualEnd = input_end;
    }

	// Print a valid object. Return 1 on success, 0 on failure. 
    // Tabs indicates indentation. CR indicates carriage return after the output.
    virtual int Print (FILE* output_file, int tabs, bool cr)
    {
    	PrintTabs (output_file, tabs);
	    fprintf (output_file, "%s", Text.c_str());
        if (cr && Text.c_str()[Text.length()-1] != '\n') fprintf (output_file, "\n");
        return 1;
    }
};

// This is the base class for a UNA object that has sub-objects.
// It has the capability to find Cpp comments between the objects and add them automatically.
class UNA_OBJECT_ARRAY: public UNA_OBJECT
{
protected:
	// Array of subobjects
	list<UNA_OBJECT*> SubObjects;
    
    // Compare function for sort. It sorts the objects as they appear in the input file.
    static bool Compare (UNA_OBJECT* first, UNA_OBJECT* second)
    {
    	return (first->GetStart() < second->GetStart()) ? true: false;
    }
    
public:
	// The constructor of the child class will load the object and update the Valid flag and
    // ActualStart and ActualEnd.
	UNA_OBJECT_ARRAY(UNA_OBJECT* parent, const char* keyword): 
    	UNA_OBJECT(parent, keyword) {}

	// Clean up:
	~UNA_OBJECT_ARRAY()
    {
    	list<UNA_OBJECT*>::iterator iter;
        for (iter = SubObjects.begin(); iter != SubObjects.end(); ++iter)
        	delete *iter;
    }

	// Find comments and add them to the list of objects. The objects must have been detected
    // already. It ensures the comments are placed between the objects as in the original file.
    // Returns 1 on success, 0 otherwise. It will also convert objects to comments if it
    // detects that they have been commented out.
	int FindCppComments(const char* input_start, const char* input_end)
    {
    	// Sort the objects by the order in the input file:
    	SubObjects.sort(Compare);
        
        // Walk the input block looking for both types of comments:
        bool foundlinecomment = false;
        bool foundblockcomment = false;
        bool foundendofcomment = false;
        const char * pwalk = input_start;
        const char * pcommentstart;
        list<UNA_OBJECT*>::iterator iter = SubObjects.begin();
        int objectnum = SubObjects.size();
        int curobject = 0;
        while (pwalk <= input_end)
        {
        	// Determine if we are in a comment and what kind:
        	if (foundlinecomment)
            {
	            if (pwalk[0] == '\n')
                	foundendofcomment = true;
            }
            else if (foundblockcomment)
            {
	            if (pwalk[0] == '*' && pwalk[1] == '/' )
                {
                	foundendofcomment = true;
                    ++pwalk;
                    //pwalk +=2;
                    // Include the following white spaces into the comment:
					//while (pwalk <= input_end && isspace(*pwalk)) ++pwalk;
                    //--pwalk;
                }    
            }
            else if (pwalk[0] == '/')
            {
            	if (pwalk[1] == '/')
                {
	                foundlinecomment = true;
                    //--pwalk;
                    // Include the leading white spaces into the comment:
					//while (pwalk >= input_start && (*pwalk == '\t' || *pwalk == ' ')) --pwalk;
                    //++pwalk;
                    pcommentstart = pwalk;
                }    
		        else if (pwalk[1] == '*')
                {
	                foundblockcomment = true;
                    //--pwalk;
                    // Include the leading white spaces into the comment:
					//while (pwalk >= input_start && (*pwalk == '\t' || *pwalk == ' ')) --pwalk;
                    //++pwalk;
                    pcommentstart = pwalk;
                }    
            }

			// Found the end of a comment so deal with it:            
            if (foundendofcomment)    
            {
            	// Prepare flags for the next comment:
        		foundlinecomment = foundblockcomment = foundendofcomment = false;
            	
				bool needtoaddcomment = true;
                // Loop through SubObjects up to that point to find where to place the comment:
                while (curobject < objectnum)
                {
					// If object is before the comment, let's go to the next object.
                	if ((*iter)->GetEnd() < pcommentstart)
                    {
                    	 ++iter; ++curobject; 
                    	continue;
                    }    

                	// If the object is after the comment, the comment needs to be inserted before it:
                	if ((*iter)->GetStart() > pwalk)
                    {
            		    UNA_OBJECT* pCom = new UNA_TEXT (this, "CppComment", pcommentstart, pwalk);
						SubObjects.insert(iter, pCom);	      
                        needtoaddcomment = false;
                    	++curobject; ++objectnum;
                        break;          
                    }
                    
                    // If the comment is within the object - that object will deal with it.
                	if ((*iter)->GetStart() < pcommentstart && (*iter)->GetEnd() > pwalk)
                    {
                        needtoaddcomment = false;
						break;
                    }    
                        
                	// This leaves the case when the object is within the comment and it needs
                    // to be removed. The comment will be added when all objects are removed.
                    list<UNA_OBJECT*>::iterator itertodelete = iter++; 
                    delete *itertodelete;
					SubObjects.erase(itertodelete);
                    --objectnum;
                }
                // Add the comment if it ends up the last or only object:
                if (needtoaddcomment)
                {
            		UNA_OBJECT* pCom = new UNA_TEXT (this, "CppComment", pcommentstart, pwalk);
					SubObjects.push_back(pCom);	      
                    ++curobject; ++objectnum;
                }
            }
			++pwalk;            
        }
    	return 1;
    }

	// Translate the subobjects to the latest format.
    // Return 1 on success, 2 for warning, 0 otherwise.
    virtual int Translate () 
    {
        int ret = 1;
        for (list<UNA_OBJECT*>::iterator iter = SubObjects.begin(); 
        	ret && iter != SubObjects.end(); ++iter)
            ret = (*iter)->Translate();
    	return ret;
    }

	// Print a valid object. Return 1 on success, 0 on failure.     
    // Tabs indicates indentation. CR indicates carriage return after the output.
    virtual int Print (FILE* output_file, int tabs, bool cr)
    {
    	PrintTabs (output_file, tabs);
        fprintf (output_file, "%s { ", Keyword.c_str());

        for (list<UNA_OBJECT*>::iterator iter = SubObjects.begin(); 
        	iter != SubObjects.end(); ++iter)
            (*iter)->Print(output_file, 0, false);
        
        if (cr) fprintf (output_file, "}\n");
        else fprintf (output_file, "}");

        return 1;
    }
};

// This is the class for a UNA equation object
// It can represent the following:
// 	keyword = value;   or
// 	keyword[index] = value; 
// For example:
//	__MaxSite = 2;
class UNA_EQUATION: public UNA_OBJECT
{
protected:
    // Value:
    string Value;
    
    // Index. A negative value means it's non existent.
    int Index;

public:
	// Load the object:
	UNA_EQUATION (UNA_OBJECT* parent, const char* keyword, 
    	const char* input_start, const char* input_end):
    	UNA_OBJECT(parent, keyword)
    {
		// Find the keyword:
		int len;
    	const char * pkeyword = findkeyword (input_start, input_end, '{', '}', keyword, len);
        if (pkeyword)
        {
        	// Find the index if it exists:
        	if (pkeyword[len] == '[')
            {
		        //sscanf tries to find \0 in the string so let's give it one:
    		    char nextchar = input_end[1];
    			*(char*)(input_end + 1) = 0;
            	sscanf(pkeyword + len + 1, "%d", &Index);
	    		*(char*)(input_end + 1) = nextchar;
            }    
            else Index = -1;    
			
            // Find the equal:
	    	const char * pequal = strchr (pkeyword + len, input_end, '=');
        	if (pequal)
            {
            	// Find the semicolon:
		    	const char * psemi = strchr (pequal, input_end, ';');
    	    	if (psemi)
                {
	            	// Find the beginning of the value:
			    	const char * pvalue = searchnonspace (pequal+1, psemi-1);
                    if (pvalue)
                    {
	                    // Get the value:
    	                *(char*)psemi = 0;
        	            Value = pvalue;
            	        *(char*)psemi = ';';
                	    Valid = true;
						ActualStart = pkeyword;
                    	ActualEnd = psemi;
                    }    
                }
            }
        }    
    }

    // Print a valid object. Return 1 on success, 0 on failure. 
    // Tabs indicates indentation. CR indicates carriage return after the output.
    virtual int Print (FILE* output_file, int tabs, bool cr)
    {
        PrintTabs (output_file, tabs);
        if (Index >=0)
            fprintf (output_file, "%s[%d] = %s;", Keyword.c_str(), Index, Value.c_str());
        else
            fprintf (output_file, "%s = %s;", Keyword.c_str(), Value.c_str());
        if (cr) fprintf (output_file, "\n");
        return 1;
    }
};


// This is the class for a UNA comment object
// It differs from UNA_EQUATION in that there can be semicolon in the comment text.
// For example:
//	__Comment = "abcd; efgh";
class UNA_COMMENT: public UNA_OBJECT
{
    // Value:
    string Value;
    
public:
	// Load the object:
	UNA_COMMENT (UNA_OBJECT* parent, const char* keyword, 
    	const char* input_start, const char* input_end):
    	UNA_OBJECT(parent, keyword)
    {
		// Find the keyword:
		int len;
    	const char * pkeyword = findkeyword (input_start, input_end, '{', '}', keyword, len);
        if (pkeyword)
        {
            // Find the equal:
	    	const char * pequal = strchr (pkeyword + len, input_end, '=');
        	if (pequal)
            {
            	// Find the first quote:
		    	const char * pquote = strchr (pequal+1, input_end, '"');
    	    	if (pquote)
                {
	            	// Find the second quote:
			    	pquote = strchr (pquote+1, input_end, '"');
    		    	if (pquote)
            	    {
		            	// Find the semicolon:
				    	const char * psemi = strchr (pquote+1, input_end, ';');
    	    			if (psemi)
                		{
	            			// Find the beginning of the value:
			    			const char * pvalue = searchnonspace (pequal+1, psemi-1);
                    		if (pvalue)
                    		{
	                    		// Get the value:
    	                		*(char*)psemi = 0;
		        	            Value = pvalue;
        		    	        *(char*)psemi = ';';
                			    Valid = true;
								ActualStart = pkeyword;
		                    	ActualEnd = psemi;
                            }
                        }        
                    }    
                }
            }
        }    
    }

    // Print a valid object. Return 1 on success, 0 on failure. 
    // Tabs indicates indentation. CR indicates carriage return after the output.
    virtual int Print (FILE* output_file, int tabs, bool cr)
    {
        PrintTabs (output_file, tabs);
        fprintf (output_file, "%s = %s;", Keyword.c_str(), Value.c_str());
        if (cr) fprintf (output_file, "\n");
        return 1;
    }
};

// This is the class for anonymous block object in the AdapterBoard object (e.g. __Background {}).
// This object is ignorant of the contents between the brackets.
class UNA_BLOCK: public UNA_OBJECT
{
protected:
    // Block contents:
    string Contents;

public:
	// Load the object:
	UNA_BLOCK (UNA_OBJECT* parent, const char* keyword, 
    	const char* input_start, const char* input_end): 
    	UNA_OBJECT(parent, keyword)
	{
		// Find the keyword:
		int len;
    	const char * pkeyword = findkeyword (input_start, input_end, '{', '}', keyword, len);
        if (pkeyword)
        {
	        // Find the braces:
	        const char *popenbrace, *pclosebrace;
		    findbrackets (pkeyword, input_end, '{', '}', popenbrace, pclosebrace);
            if (popenbrace && pclosebrace)
        	{
				ActualStart = pkeyword;
	            ActualEnd = pclosebrace;
		    	Keyword = keyword;
                
	            // Get the contents:
    	        *(char*)pclosebrace = 0;
        	    Contents = popenbrace+1;
    	        *(char*)pclosebrace = '}';
                
		        Valid = true;
                return;
            }
		}
    }
    
	// Print a valid object. Return 1 on success, 0 on failure. 
    // Tabs indicates indentation. CR indicates carriage return after the output.
    virtual int Print (FILE* output_file, int tabs, bool cr)
    {
    	PrintTabs (output_file, tabs);
        fprintf (output_file, "%s {%s}\n", Keyword.c_str(), Contents.c_str());
        return 1;
    }
};

// This is the class for a SerMap object in the AdapterBoard object.
// It really uses UNA_BLOCK, but it is derived in order to specialize the printout because
// the object writer in Unison uses an 8-space intendation for this object as opposed to a tab.
class UNA_SERMAP: public UNA_BLOCK
{
public:
	// Load the object:
	UNA_SERMAP (UNA_OBJECT* parent, const char* keyword, 
    	const char* input_start, const char* input_end): 
    	UNA_BLOCK(parent, keyword, input_start, input_end){}

	// Print a valid object. Return 1 on success, 0 on failure. 
    // Tabs indicates indentation. CR indicates carriage return after the output.
    virtual int Print (FILE* output_file, int tabs, bool cr)
    {
        fprintf (output_file, "        %s {%s}\n", Keyword.c_str(), Contents.c_str());
        return 1;
    }
};


// This is the class for the new Instrument object to carry it over.
class UNA_INSTRUMENT: public UNA_BLOCK
{
public:
	// Load the object:
	UNA_INSTRUMENT (UNA_OBJECT* parent, const char* keyword, 
    	const char* input_start, const char* input_end);

	// No print is necessary. The parent takes care of this field.
    virtual int Print (FILE* output_file, int tabs, bool cr)
    {return 1;}
};


// This is the class for a UNA equation in the __Pin object. The only difference from
// UNA_EQUATION is that a space is printed after it.
class UNA_PIN_EQUATION: public UNA_EQUATION
{
public:
	// Load the object:
	UNA_PIN_EQUATION (UNA_OBJECT* parent, const char* keyword, 
    	const char* input_start, const char* input_end):
    	UNA_EQUATION(parent, keyword, input_start, input_end) {}

	// Print a valid object. Return 1 on success, 0 on failure. 
    // Tabs indicates indentation. CR indicates carriage return after the output.
    virtual int Print (FILE* output_file, int tabs, bool cr)
    {
    	UNA_EQUATION::Print (output_file, tabs, false);
        fprintf (output_file, " ");
		return 1;
    }
};

// This is the class for a UNA TesterChannel equation in the __Connection object. 
// It has the capability to translate the syntax to SlotChannel format.
class UNA_TESTER_CHANNEL: public UNA_PIN_EQUATION
{
public:
	// Load the object:
	UNA_TESTER_CHANNEL (UNA_OBJECT* parent, const char* keyword, 
    	const char* input_start, const char* input_end):
    	UNA_PIN_EQUATION(parent, keyword, input_start, input_end) {}

	// Translate the object keyword&data to the latest format.
    // Return 1 on success, 2 for warning, 0 otherwise.
    virtual int Translate();
};


// This is the class for a UNA SlotChannel equation in the __Connection object. 
// The translation is a no-op except that it adds a board to the board database.
class UNA_SLOT_CHANNEL: public UNA_PIN_EQUATION
{
public:
	// Load the object:
	UNA_SLOT_CHANNEL (UNA_OBJECT* parent, const char* keyword, 
    	const char* input_start, const char* input_end):
    	UNA_PIN_EQUATION(parent, keyword, input_start, input_end) {}

	// Translate the object keyword&data to the latest format.
    // Return 1 on success, 2 for warning, 0 otherwise.
    virtual int Translate();
};


// This is the class for a UNA comment in the __Pin object. The only difference from
// UNA_COMMENT is that a space is printed after it.
class UNA_PIN_COMMENT: public UNA_COMMENT
{
public:
	// Load the object:
	UNA_PIN_COMMENT (UNA_OBJECT* parent, const char* keyword, 
    	const char* input_start, const char* input_end):
    	UNA_COMMENT(parent, keyword, input_start, input_end) {}

	// Print a valid object. Return 1 on success, 0 on failure. 
    // Tabs indicates indentation. CR indicates carriage return after the output.
    virtual int Print (FILE* output_file, int tabs, bool cr)
    {
    	UNA_COMMENT::Print (output_file, tabs, false);
        fprintf (output_file, " ");
		return 1;
    }
};


// This is the class for the Connection object in the Pin object. For example:
// __Connection[0] { __Resource = shared; __TesterChannel[1] = OVI3; __TesterChannel[2] = OVI4; }
class UNA_CONNECTION: public UNA_OBJECT_ARRAY
{
	// Store the resource type names here. 
    vector<string> ResourceTypeNames;
    
public:
	// Load the object:
	UNA_CONNECTION (UNA_OBJECT* parent, const char* keyword, const char* input_start, const char* input_end): 
    	UNA_OBJECT_ARRAY(parent, keyword)
	{
		// Find the keyword:
        int len;
    	const char * pkeyword = findkeyword (input_start, input_end, '{', '}', keyword, len);
        if (pkeyword)
        {
	        // Find the braces:
	        const char *popenbrace, *pclosebrace;
		    findbrackets (pkeyword+len, input_end, '{', '}', popenbrace, pclosebrace);
            if (popenbrace && pclosebrace)
        	{
				ActualStart = pkeyword;
	            ActualEnd = pclosebrace;
                
                // Carry over the Instrument object:
		    	UNA_INSTRUMENT* pInstr = new UNA_INSTRUMENT (this, "__Instrument", popenbrace+1, pclosebrace-1);
        		if (pInstr->IsValid()) SubObjects.push_back(pInstr);
                else delete pInstr;

                // Read the sub-objects:
		    	UNA_PIN_EQUATION* pEQ = new UNA_PIN_EQUATION (this, "__Resource", popenbrace+1, pclosebrace-1);
        		if (pEQ->IsValid()) SubObjects.push_back(pEQ);
                else delete pEQ;
                
		        const char* start = popenbrace+1;
        		UNA_TESTER_CHANNEL* pTCH = new UNA_TESTER_CHANNEL (this, "__TesterChannel", start, pclosebrace-1);
        		while (pTCH->IsValid())
        		{
            		SubObjects.push_back(pTCH);
            		start = pTCH->GetEnd()+1;
	        		pTCH = new UNA_TESTER_CHANNEL (this, "__TesterChannel", start, pclosebrace-1);
        		}
		        delete pTCH;

				// Carry over all resources that have already been translated:
		        start = popenbrace+1;
        		UNA_SLOT_CHANNEL* pSCH = new UNA_SLOT_CHANNEL (this, "__SlotChannel", popenbrace+1, pclosebrace-1);
        		while (pSCH->IsValid())
        		{
            		SubObjects.push_back(pSCH);
            		start = pSCH->GetEnd()+1;
	        		pSCH = new UNA_SLOT_CHANNEL (this, "__SlotChannel", start, pclosebrace-1);
        		}
		        delete pSCH;
		
    			// Process the comments:
        		if (FindCppComments(ActualStart, ActualEnd))
	                Valid = true;
                return;
            }
		}
    }
    
    // Add a resource type name. This is called by the TesterChannel children
    // during the translation to report the type of resource they have found.
    // The redundant resource type names are ignored.
    void AddResourceType(const char *resource_type_name)
    {
    	vector<string>::const_iterator iter;
        for (iter = ResourceTypeNames.begin(); 
        	 iter != ResourceTypeNames.end(); ++iter)
        	if (*iter == resource_type_name) return;     
    	ResourceTypeNames.push_back (string(resource_type_name));
    }
    
    // Get a resource type name by index, NULL if the index is not valid.
    const char* GetResourceType(unsigned index = 0) const
    {
    	return (index < ResourceTypeNames.size()) ? ResourceTypeNames[index].c_str(): NULL;
    }

    // Get the resource type count.
    unsigned GetResourceTypeCount() const
    {
    	return ResourceTypeNames.size();
    }
    
	// Print a valid object. Return 1 on success, 0 on failure. 
    // Tabs indicates indentation. CR indicates carriage return after the output.
    virtual int Print (FILE* output_file, int tabs, bool cr)
    {
        if (cr)
        	fprintf (output_file, "\n\t\t");
        fprintf (output_file, "%s { ", Keyword.c_str());

		// Print the resource type names:
        if (ResourceTypeNames.size())
        {
	    	vector<string>::const_iterator 
            	iter = ResourceTypeNames.begin();
	        fprintf (output_file, "__Instrument { \"%s", (*iter++).c_str());
    	    for (;iter != ResourceTypeNames.end(); ++iter)
		        fprintf (output_file, ", %s", (*iter).c_str());
	        fprintf (output_file, "\" }; ");
        }

		// Print the subobjects:
        for (list<UNA_OBJECT*>::iterator iter = SubObjects.begin(); 
        	iter != SubObjects.end(); ++iter)
            (*iter)->Print(output_file, 0, false);
        
        fprintf (output_file, "}");
        return 1;
    }
};


// Translate the tester channel object keyword&data to the latest format.
// Return 1 on success, 2 for warning, 0 otherwise.
int UNA_TESTER_CHANNEL::Translate ()
{
	vector<RESOURCE_TRANSLATOR*>::iterator iter;
	for (iter = ResourceTranslators.begin(); iter != ResourceTranslators.end(); ++iter)
    {
    	const char* resname = (*iter)->Translate(Value.c_str());
        if (resname)
        {
        	Value = resname;
            Keyword = "__SlotChannel";
            for (unsigned index = 0; index < (*iter)->GetResourceTypeCount(); ++index)
	            dynamic_cast<UNA_CONNECTION*>(Parent)->AddResourceType((*iter)->GetResourceTypeName(index));
        	return 1;
        }
    }	
	cout << "ERROR: Unknown or invalid tester resource (" << string(Value.c_str()) << ")!"<< endl;
	return 2;
}

// Translate the tester channel object keyword&data to the latest format.
// Return 1 on success, 2 for warning, 0 otherwise. 
int UNA_SLOT_CHANNEL::Translate ()
{
	// There is nothing to translate on these for now, just
    // need to add a board to the board database.
    
    // If no instrument is specified in the UNA connection object,
    // there is nothing we can do:
    UNA_CONNECTION* connection = dynamic_cast<UNA_CONNECTION*>(Parent);
    unsigned resource_type_count = connection->GetResourceTypeCount();
    if (!resource_type_count)
    	return 1;

    // If the resource name has no slot in it, there is nothing we can do:    
    size_t dotpos = Value.find_first_of('.');
    if (dotpos == string::npos || dotpos < 5)
    	return 1;
    
	// Get the slot number:
    int prefixsize = (*(Value.c_str()) == '@') ? 5: 4;
    string slotstr = Value.substr(prefixsize, dotpos - prefixsize);    
    int slot;
    sscanf(slotstr.c_str(), "%d", &slot);

	// Get the channel number:
    size_t underpos = Value.find_first_of('_');
    int channel;
    if (underpos == string::npos)
    	channel = 0;
    else
	    sscanf(Value.c_str()+underpos+1, "%d", &channel);
    
    // Find a matching board info from the resource translators:
    vector<RESOURCE_TRANSLATOR*>::iterator trans_iter;
    for (unsigned resource_type_index = 0; 
    	 resource_type_index < resource_type_count; ++resource_type_index)
		for (trans_iter = ResourceTranslators.begin(); 
        	 trans_iter != ResourceTranslators.end(); ++trans_iter)
    	{
    		const BOARD_DATABASE::BOARD_INFO& board_info = (*trans_iter)->GetValidBoardInfo (
            	connection->GetResourceType(resource_type_index), channel);
    		if (board_info.IsValid())
        	{
        		// Add a board to the database and bail out:
        		BOARD_DATABASE::GetInstance().AddBoard(slot, board_info);
            	return 1;
        	}
    	}
	return 1;
}

// UNA_INSTRUMENT constructor. Needs to be after UNA_CONNECTION since it
// has to report the resource types to it.
UNA_INSTRUMENT::UNA_INSTRUMENT (UNA_OBJECT* parent, const char* keyword, 
	const char* input_start, const char* input_end): 
	UNA_BLOCK(parent, keyword, input_start, input_end)
{
	if (!IsValid()) return;
    
    // Find the instrument types and report them to the parent.
    // Copy the data first so that we can do strtok on it.
    int size = ActualEnd - ActualStart;
    char* pbuff = new char[size];
    memcpy (pbuff, ActualStart, size);
    pbuff[size-1] = 0;
    
    // Find the beginning of the quoted string:
    char* pquote = strchr (pbuff, '"');
    const char* delims = ", {}\"";
    if (pquote)
    {
    	char* tok = strtok (pquote+1, delims);
    	while (tok)
        {
            dynamic_cast<UNA_CONNECTION*>(Parent)->AddResourceType(tok);
            tok = strtok (NULL, delims);
        }	
    }
    delete[] pbuff;
}


// This is the class for the Pin object in the AdapterBoard object. For example:
//	__Pin { __Name = Pin1; __Comment = "Com1"; __Ppid = "1"; __XCoord = (0,0); __Shape = 0; __PinType = VIPT; 
//		__Connection[0] { __TesterChannel[1] = OVI1; __TesterChannel[2] = OVI2; }
//	}
class UNA_PIN: public UNA_OBJECT_ARRAY
{
	// Indicates if the statement is in a signle line or not.
	bool SingleLine;
public:
	// Load the object:
	UNA_PIN (UNA_OBJECT* parent, const char* keyword, 
    	const char* input_start, const char* input_end): 
    	UNA_OBJECT_ARRAY(parent, keyword), SingleLine(false)
	{
		// Find the keyword:
        int len;
    	const char * pkeyword = findkeyword (input_start, input_end, '{', '}', keyword, len);
        if (pkeyword)
        {
	        // Find the braces:
	        const char *popenbrace, *pclosebrace;
		    findbrackets (pkeyword+len, input_end, '{', '}', popenbrace, pclosebrace, &SingleLine);
            if (popenbrace && pclosebrace)
        	{
				ActualStart = pkeyword;
	            ActualEnd = pclosebrace;

                // Read the sub-objects:
		    	UNA_PIN_EQUATION* pEQ = new UNA_PIN_EQUATION (this, "__Name", popenbrace+1, pclosebrace-1);
        		if (pEQ->IsValid()) SubObjects.push_back(pEQ);
                else delete pEQ;
                
		    	UNA_PIN_COMMENT* pCom = new UNA_PIN_COMMENT (this, "__Comment", popenbrace+1, pclosebrace-1);
        		if (pCom->IsValid()) SubObjects.push_back(pCom);
                else delete pCom;
                
		    	pEQ = new UNA_PIN_EQUATION (this, "__Ppid", popenbrace+1, pclosebrace-1);
        		if (pEQ->IsValid()) SubObjects.push_back(pEQ);
                else delete pEQ;
                
		    	pEQ = new UNA_PIN_EQUATION (this, "__XCoord", popenbrace+1, pclosebrace-1);
        		if (pEQ->IsValid()) SubObjects.push_back(pEQ);
                else delete pEQ;
                
		    	pEQ = new UNA_PIN_EQUATION (this, "__Shape", popenbrace+1, pclosebrace-1);
        		if (pEQ->IsValid()) SubObjects.push_back(pEQ);
                else delete pEQ;

		    	pEQ = new UNA_PIN_EQUATION (this, "__PinType", popenbrace+1, pclosebrace-1);
        		if (pEQ->IsValid()) SubObjects.push_back(pEQ);
                else delete pEQ;
                
		    	UNA_CONNECTION* pCon = new UNA_CONNECTION (this, "__Connection[0]", popenbrace+1, pclosebrace-1);
        		if (pCon->IsValid()) SubObjects.push_back(pCon);
                else delete pCon;
                
    			// Process the comments:
        		if (FindCppComments(ActualStart, ActualEnd))
			        Valid = true;
                return;
            }
		}
    }
    
	// Print a valid object. Return 1 on success, 0 on failure. 
    // Tabs indicates indentation. CR indicates carriage return after the output.
    virtual int Print (FILE* output_file, int tabs, bool cr)
    {
        fprintf (output_file, "\t%s { ", Keyword.c_str());

        for (list<UNA_OBJECT*>::iterator iter = SubObjects.begin(); 
        	iter != SubObjects.end(); ++iter)
            (*iter)->Print(output_file, 0, 
            	(strcmp((*iter)->GetKeyword(), "__Connection[0]")) ? false: !SingleLine);
        
        if (SingleLine)
	        fprintf (output_file, "}\n");
        else    
	        fprintf (output_file, "\n\t}\n");
        return 1;
    }
};

// This is the class for the TesterChannelCal object object in the Adapterboard object. For example:
// __TesterChannelCal 1 = __Expression { __String = "1ns"; __Type = s; }
class UNA_TESTER_CHANNEL_CAL: public UNA_OBJECT
{
	string 		ResourceName;
	UNA_BLOCK* 	pExpression;
public:
	// Load the object:
	UNA_TESTER_CHANNEL_CAL (UNA_OBJECT* parent, const char* keyword,
    	const char* input_start, const char* input_end): 
    	UNA_OBJECT(parent, keyword), pExpression(NULL)
	{
		// Find the keyword:
        int len;
    	const char * pkeyword = findkeyword (input_start, input_end, '{', '}', keyword, len);
        if (pkeyword)
        {
	        // Get the channel number:
            char buffer[64];
		    //sscanf tries to find \0 in the string so let's give it one:
    		char nextchar = input_end[1];
    		*(char*)(input_end + 1) = 0;
            sscanf(pkeyword + len, "%63s", buffer);  //SPR 161389
	    	*(char*)(input_end + 1) = nextchar;
            ResourceName = buffer;

			// Get the expression:
		   	pExpression = new UNA_BLOCK (this, "__Expression", pkeyword+len, input_end);
        	if (pExpression->IsValid())
            {
				ActualStart = pkeyword;
            	ActualEnd = pExpression->GetEnd();
                Valid = true;
            }
		}
    }
    
	// Translate the tester channel object keyword&data to the latest format.
    // Return 1 on success, 2 for warning, 0 otherwise.
	int Translate ()
	{
		vector<RESOURCE_TRANSLATOR*>::iterator iter;
		for (iter = ResourceTranslators.begin(); iter != ResourceTranslators.end(); ++iter)
  	  	{
    		const char* resname = (*iter)->Translate(ResourceName.c_str());
       	 	if (resname)
        	{
        		ResourceName = resname;
            	Keyword = "__SlotChannelCal";
        		return 1;
        	}
    	}	
		cout << "ERROR: Unknown tester resource (" << string(ResourceName.c_str()) << ")!"<< endl;
		return 2;
	}

	// Print a valid object. Return 1 on success, 0 on failure. 
    // Tabs indicates indentation. CR indicates carriage return after the output.
    virtual int Print (FILE* output_file, int tabs, bool cr)
    {
    	PrintTabs (output_file, tabs);
        fprintf (output_file, "%s %s = ", Keyword.c_str(), ResourceName.c_str());
		pExpression->Print(output_file, 0, true);
        return 1;
    }

	~UNA_TESTER_CHANNEL_CAL()
    {delete pExpression;}
};    

// This is the class for translated SlotChannelCal objects to ensure they are
// carried over.
class UNA_SLOT_CHANNEL_CAL: public UNA_TESTER_CHANNEL_CAL
{
public:
	UNA_SLOT_CHANNEL_CAL (UNA_OBJECT* parent, const char* keyword,
    	const char* input_start, const char* input_end): 
    	UNA_TESTER_CHANNEL_CAL(parent, keyword, input_start, input_end) {}

	int Translate ()
	{return 1;}
};

// This is the class for the AdapterBoard object and all of its sub-objects.
class UNA_ADAPTERBOARD: public UNA_OBJECT_ARRAY
{
    // Adapterboard name:
    string Name;

public:
	// Load the object:
	UNA_ADAPTERBOARD (const char* name, const char* input_start, const char* input_end):
    	 UNA_OBJECT_ARRAY(NULL, "__AdapterBoard"), Name(name)
	{
        const char *popenbrace, *pclosebrace;
		// Find the adapter board:
        while (input_start <= input_end)
        {
			// Find the keyword:
            int len;
    		const char * pkeyword = findkeyword (input_start, input_end, '{', '}', Keyword.c_str(), len);
        	if (pkeyword)
        	{
                // Check the name
                const char *pname = tokcmp (pkeyword+len, input_end, AdapterBoard.c_str());
                if (pname)
                {
	                // Find the braces:
			    	findbrackets (pname+AdapterBoard.length(), input_end, '{', '}', popenbrace, pclosebrace);
        	        if (popenbrace && pclosebrace)
            	    {
						ActualStart = pkeyword;
	                    ActualEnd = pclosebrace;
                        break;
                    }
		            else return; // invalid syntax    
                }
                else input_start = pkeyword+len; // look for the next keyword
            }
            else return; // no adapterboard of any sort    
		}
    
        // Read the finder filter
    	UNA_EQUATION* pEQ = new UNA_EQUATION (this, "__FinderFilter", popenbrace+1, pclosebrace-1);
        if (pEQ->IsValid()) SubObjects.push_back(pEQ);
        else delete pEQ;

        // Read the comment
    	UNA_COMMENT* pCom = new UNA_COMMENT (this, "__Comment", popenbrace+1, pclosebrace-1);
        if (pCom->IsValid()) SubObjects.push_back(pCom);
        else delete pCom;

		// Read the pin objects:    
        const char* start = popenbrace+1;
        UNA_PIN* pPin = new UNA_PIN (this, "__Pin", start, pclosebrace-1);
        while (pPin->IsValid())
        {
            SubObjects.push_back(pPin);
            start = pPin->GetEnd()+1;
	        pPin = new UNA_PIN (this, "__Pin", start, pclosebrace-1);
        }
        delete pPin;
        
        // Read the background objects:
        start = popenbrace+1;
    	UNA_BLOCK* pBlock = new UNA_BLOCK (this, "__Background", start, pclosebrace-1);
        while (pBlock->IsValid())
        {
            SubObjects.push_back(pBlock);
            start = pBlock->GetEnd()+1;
	    	pBlock = new UNA_BLOCK (this, "__Background", start, pclosebrace-1);
        }
        delete pBlock;

        // Read MaxSite
    	pEQ = new UNA_EQUATION (this, "__MaxSite", popenbrace+1, pclosebrace-1);
        if (pEQ->IsValid()) SubObjects.push_back(pEQ);
        else delete pEQ;

        // Read MemLogPin: we are deprecating these
    	// pEQ = new UNA_EQUATION (this, "__MemLogPin", popenbrace+1, pclosebrace-1);
        // if (pEQ->IsValid()) SubObjects.push_back(pEQ);
        // else delete pEQ;

		// Read the channel cal objects:    
        start = popenbrace+1;
        UNA_TESTER_CHANNEL_CAL* pCal = new UNA_TESTER_CHANNEL_CAL (this, "__TesterChannelCal", start, pclosebrace-1);
        while (pCal->IsValid())
        {
            SubObjects.push_back(pCal);
            start = pCal->GetEnd()+1;
	        pCal = new UNA_TESTER_CHANNEL_CAL (this, "__TesterChannelCal", start, pclosebrace-1);
        }
        delete pCal;

		// Read the slot channel cal objects to carry them over:    
        start = popenbrace+1;
        pCal = new UNA_SLOT_CHANNEL_CAL (this, "__SlotChannelCal", start, pclosebrace-1);
        while (pCal->IsValid())
        {
            SubObjects.push_back(pCal);
            start = pCal->GetEnd()+1;
	        pCal = new UNA_SLOT_CHANNEL_CAL (this, "__SlotChannelCal", start, pclosebrace-1);
        }
        delete pCal;

		// Read the SerMap objects:    
        start = popenbrace+1;
        pBlock = new UNA_SERMAP (this, "__SerMap", start, pclosebrace-1);
        while (pBlock->IsValid())
        {
            SubObjects.push_back(pBlock);
            start = pBlock->GetEnd()+1;
	        pBlock = new UNA_SERMAP (this, "__SerMap", start, pclosebrace-1);
        }
        delete pBlock;
        
        // Read SyncToConfig
    	pEQ = new UNA_EQUATION (this, "__SyncToConfig", popenbrace+1, pclosebrace-1);
        if (pEQ->IsValid()) SubObjects.push_back(pEQ);
        else delete pEQ;
        
    	// Process the comments:
        if (FindCppComments(ActualStart, ActualEnd))
        	Valid = true;
    }
    
	// Print a valid object. Return 1 on success, 0 on failure. 
    // Tabs indicates indentation. CR indicates carriage return after the output.
    virtual int Print (FILE* output_file, int tabs, bool cr)
    {
        fprintf (output_file, "%s %s {\n", Keyword.c_str(), Name.c_str());

        for (list<UNA_OBJECT*>::iterator iter = SubObjects.begin(); 
        	iter != SubObjects.end(); ++iter)
            (*iter)->Print(output_file, 1, true);
        
        fprintf (output_file, "}");
        return 1;
    }
};


void ListMode ()
// Executes in list mode. Prints a list of files, adapterboard names, and a suggested tester type
// for the specified path.
{
    FILE* pipe;
	string command = "grep -s -r --include='*.una' --include='*.uno' '\\<__AdapterBoard\\>' " + 
    	ListPath + " | grep { | grep -v 'i686_linux\\|SUBMITTED\\|ACCEPTED\\|OBSOLETE\\|='";
	pipe = popen (command.c_str(), "r");
	if (!pipe) 
    {
    	cout << "ERROR: Failed to read grep output!" << endl;
        return;
    }
    char buff[1024], path[1024];
    char *filename, *keyword, *adapterboard;  
    while (fgets(buff, 1023, pipe))
    {
        int len = strlen(buff);
        buff[--len] = 0;

    	filename = strtok (buff, ":\t");
        strcpy (path, filename);
        
        if (filename) cout << filename;		// file name
    	keyword = strtok (NULL, " \t"); 		// skip keyword
    	adapterboard = strtok (NULL, " \t"); 	
        if (adapterboard) 
        {
        	cout << " " << adapterboard;		// adapterboard name
            
            // Try to guess the tester type:
            if (strstr (strup(adapterboard), "DMDX") || strstr (strup(filename), "DMDX") ||
					 strstr (adapterboard, "PHX") || strstr (filename, "PHX"))
	        	cout << " DMDx";		// DMDx tester
            else if (strstr (adapterboard, "DMD") || strstr (filename, "DMD"))
	        	cout << " DMD";			// DMD tester
            else if (strstr (adapterboard, "XAUT") || strstr (filename, "XAUT") ||
					 strstr (adapterboard, "X_AUT") || strstr (filename, "X_AUT") ||
					 strstr (adapterboard, "FVLB") || strstr (filename, "FVLB") ||
					 strstr (adapterboard, "DCTM") || strstr (filename, "DCTM") ||
					 strstr (adapterboard, "QTMP") || strstr (filename, "QTMP") || 
					 strstr (adapterboard, "FXTMP") || strstr (filename, "FXTMP") || 
                     strstr (adapterboard, "OVI") || strstr (filename, "OVI") || 
                     strstr (adapterboard, "VI16") || strstr (filename, "VI16") || 
					 strstr (adapterboard, "HCOVI") || strstr (filename, "HCOVI") ||                      
					 strstr (adapterboard, "PADPS1") || strstr (filename, "PADPS1") ||
					 strstr (adapterboard, "FXHS") || strstr (filename, "FXHS") ||                      
					 strstr (adapterboard, "VS1K") || strstr (filename, "VS1K") ||                      
					 strstr (adapterboard, "DIGHR") || strstr (filename, "DIGHR") ||                      
					 strstr (adapterboard, "AWGHR") || strstr (filename, "AWGHR") ||                      
					 strstr (adapterboard, "RF16") || strstr (filename, "RF16") ||                      
					 strstr (adapterboard, "QFVI") || strstr (filename, "QFVI") ||                      
					 strstr (adapterboard, "FX1") || strstr (filename, "FX1") ||                      
					 strstr (adapterboard, "FX2") || strstr (filename, "FX2") ||                      
					 strstr (adapterboard, "FXHS") || strstr (filename, "FXHS") ||                      
					 strstr (adapterboard, "FXHV") || strstr (filename, "FXHV") ||                      
					 strstr (adapterboard, "PPVI") || strstr (filename, "PPVI") ||                      
					 strstr (adapterboard, "CPMU") || strstr (filename, "CPMU") ||                      
					 strstr (adapterboard, "SYSTEMX") || strstr (filename, "SYSTEMX") ||                      
					 strstr (adapterboard, "XSYSTEM") || strstr (filename, "XSYSTEM") ||                      
					 strstr (adapterboard, "HVVI") || strstr (filename, "HVVI"))
	        	cout << " EX";			// EX tester
            else if (strstr (filename, ".UNO"))
            {
            	// Try unison_config for EUTs and SUTs:
                char *pslash = strrchr (path, '/');
                if (pslash)
                {
                	// truncate after the slash:
                	pslash[1] = 0;
                	string configfile = string(path) + "unison_config";
			    	FILE* pipe2;
					string command2 = "grep -s 'STEPBUSII\\|DIBU\\|SDU' " + configfile;
					pipe2 = popen (command2.c_str(), "r");
					if (pipe2 && fgets(buff, 1023, pipe2))
                    {
				        int len = strlen(buff);
        				buff[--len] = 0;
                        if (strstr (buff, "STEPBUSII"))
				        	cout << " EX";			// EX sim
                        else if (strstr (buff, "SDU"))
				        	cout << " DMDx";		// DMDx sim
                        else 
				        	cout << " DMD";			// DMD sim
                    }
				    pclose (pipe2);
                    
                    // Check if there are two unison_config files - dmd and phx. In that
                    // case either tester type will be good. DMDx is better for the extra slots.
                    struct stat st;
                    configfile += ".phx";
		            if (!stat (configfile.c_str(), &st))
				        cout << " DMDx";			// DMDx sim

                }   
            }    
 		}               
        cout << endl;
    }
    pclose (pipe);
}

int SimMode ()
// Produces a simulator for the given adapterboard. Returns 2 for a warning, 1 on success, 0 otherwise.
{
	// Validate arguments:
    if (*(TesterType.c_str()) == 0 || *(AdapterBoard.c_str()) == 0 || *(InputFile.c_str()) == 0 ||
    	(TesterType != "DMDx" && TesterType != "DxV" && TesterType != "DMD" && 
         TesterType != "EX" && TesterType != "MX" && TesterType != "LX"))
    {
    	cout << "Valid input file, adapter board, and tester type must be specified. Skipping translation (" ;
        if (*(InputFile.c_str()) != 0) cout << InputFile;
        if (*(AdapterBoard.c_str()) != 0) cout << ", " << AdapterBoard;
        if (*(TesterType.c_str()) != 0) cout << ", " << TesterType;
        cout << ")!" << endl;
        return 2;
    }

    cout << "Generating simulator " << SimName<< " for " << AdapterBoard << " from " << InputFile << " for " << TesterType << "..." << endl;

	// Load the file:
    struct stat st;
	if (stat (InputFile.c_str(), &st))
    {
		cout << "ERROR: Cannot access file (" << InputFile << ")!" << endl;
        return 0;
    }
    unsigned filesize = st.st_size;
    char *inputbuff = new char[filesize+1];
    FILE* f = fopen (InputFile.c_str(), "r");
	if (!f || !fread (inputbuff, filesize, 1, f))
    {
		cout << "ERROR: Cannot access file (" << InputFile << ")!" << endl;
        delete[] inputbuff;
        return 0;
    }
    inputbuff[filesize] = 0;
    if (f) fclose (f);
    
    // Search for the adapterboard and load it:
    UNA_ADAPTERBOARD* ab = new UNA_ADAPTERBOARD(AdapterBoard.c_str(), 
    											inputbuff, inputbuff+filesize-1);
    
    // Bail out if the adapterboard is not valid:
    if (!ab->IsValid())
    {
		cout << "ERROR: Valid adapterboard not found!" << endl;
		delete ab;
		delete[] inputbuff;
		return 0;
    }
        
	// Create the resource translators for the current tester type. 
    // LX and MX are the same.
    if (TesterType == "DMD")
		CreateDMDResourceTranslators();
	else if (TesterType == "DMDx" || TesterType == "DxV")
		CreateDMDxResourceTranslators();
	else if (TesterType == "EX")
		CreateEXResourceTranslators();
	else CreateMXResourceTranslators();

	// The translation will fill up the board database:
	int ret = ab->Translate();
    DeleteResourceTranslators();
	delete ab;
	delete[] inputbuff;
    if (!ret) return ret;

	// Treat the SimName as a path if it contains a foreslash, 
    // otherwise prefix it with $HOME/synchro_sim.
	string sim_path;
    if (SimName.find('/') == string::npos)
    {
    	char* home_dir = getenv("HOME");
    	if (!home_dir)
    	{
			cout << "ERROR: Cannot obtain home directory path!" << endl;
			return 0;
    	}
    	sim_path = string(home_dir) + "/synchro_sim/" + SimName;
	}
    else
    	sim_path = SimName;

	// Clean up existing sim:
    string command = string("rm -r -f ") + sim_path;
    system (command.c_str());
    
    // Create sim directories:
    command = string("mkdir ") + sim_path;
    system (command.c_str());

    string pwrup_path = sim_path + "/pwrup";
    command = string("mkdir ") + pwrup_path;
    system (command.c_str());
    
    // Create the sim generator:
    SIM_GENERATOR* simgen;
    if (TesterType == "DMD")
		simgen = new DMD_SIM_GENERATOR("DMD", "D10", 0);
	else if (TesterType == "DMDx")
		simgen = new DMDX_SIM_GENERATOR("DMDx", "DMDx", 0);
	else if (TesterType == "DxV")
		simgen = new DXV_SIM_GENERATOR("DMDx", "DMDx", 0);
	else if (TesterType == "EX")
		simgen = new X_SIM_GENERATOR("XS", "EX", 4);
	else if (TesterType == "MX")
		simgen = new X_SIM_GENERATOR("XS", "MX", 4);
	else     
		simgen = new X_SIM_GENERATOR("XS", "LX", 4);

    ret = simgen->CreatePwrupFiles(pwrup_path);
    delete simgen;
    return ret;
}



int SingleMode ()
// Translates a single adapterboard. Returns 2 for a warning, 1 on success, 0 otherwise.
{
	// Validate arguments:
    if (*(TesterType.c_str()) == 0 || *(AdapterBoard.c_str()) == 0 || *(InputFile.c_str()) == 0 ||
    	(TesterType != "DMDx" && TesterType != "DMD" && 
         TesterType != "EX" && TesterType != "MX" && TesterType != "LX"))
    {
    	cout << "Valid input file, adapter board, and tester type must be specified. Skipping translation (" ;
        if (*(InputFile.c_str()) != 0) cout << InputFile;
        if (*(AdapterBoard.c_str()) != 0) cout << ", " << AdapterBoard;
        if (*(TesterType.c_str()) != 0) cout << ", " << TesterType;
        cout << ")!" << endl;
        return 2;
    }

	// Add extension if specified:
	if (*(Extension.c_str()) != 0)
   	OutputFile += Extension;

    cout << "Translating " << AdapterBoard << " from " << InputFile << " to " << OutputFile << " for " << TesterType << "..." << endl;

	// Load the file:
    struct stat st;
	if (stat (InputFile.c_str(), &st))
    {
		cout << "ERROR: Cannot access file (" << InputFile << ")!" << endl;
        return 0;
    }
    unsigned filesize = st.st_size;
    char *inputbuff = new char[filesize+1];
    FILE* f = fopen (InputFile.c_str(), "r");
	if (!f || !fread (inputbuff, filesize, 1, f))
    {
		cout << "ERROR: Cannot access file (" << InputFile << ")!" << endl;
        delete[] inputbuff;
        return 0;
    }
    inputbuff[filesize] = 0;
    if (f) fclose (f);
    
    // Search for the adapterboard and load it:
    UNA_ADAPTERBOARD* ab = new UNA_ADAPTERBOARD(AdapterBoard.c_str(), 
    											inputbuff, inputbuff+filesize-1);
    
    int ret = 0;
    // Save the translated output file if the adapterboard is valid: 
    if (ab->IsValid())
    {
#ifndef DEBUG_NO_TRANSLATION
		// Create the resource translators for the current tester type. 
    	// LX and MX are the same.
    	if (TesterType == "DMD")
			CreateDMDResourceTranslators();
		else if (TesterType == "DMDx")
			CreateDMDxResourceTranslators();
		else if (TesterType == "EX")
			CreateEXResourceTranslators();
		else CreateMXResourceTranslators();

		ret = ab->Translate();
        DeleteResourceTranslators();
    	if (!ret)
    	{
			delete ab;
			delete[] inputbuff;
     	   	return ret;
    	}
#endif

	    FILE* f = fopen (OutputFile.c_str(), "w+");
        int blocksize = ab->GetStart() - inputbuff;
		if (!f || !fwrite (inputbuff, blocksize, 1, f))
			cout << "ERROR: Cannot access file (" << OutputFile << ")!" << endl;
        else
        {    
            ret = ab->Print(f, 0, true);
            
    	    if (ret == 1)
	        { 
    		    blocksize = inputbuff + filesize - ab->GetEnd() - 1;
				if (!fwrite (ab->GetEnd()+1, blocksize, 1, f))
    			{
					cout << "ERROR: Cannot access file (" << OutputFile << ")!" << endl;
                    ret = 0;
                }    
            }
        }        
		if (f) fclose (f);
    }    
   	else         
		cout << "ERROR: Valid adapterboard not found!" << endl;

	delete ab;
	delete[] inputbuff;

#ifdef DEBUG_DIFF    
    // Do a diff to examine the changes for debugging purposes:    
    if (ret = 1)
    {
    	string command = string("cleardiff -blank_ignore ") + InputFile + " " + OutputFile;
    	system (command.c_str());
    }
#endif
        
    return ret;
}

void BatchMode ()
// Goes through the batch file and from each line reads filename, adapterboard name and tester type.
// Then it translates the given adapterboard.
{
	cout << "Processing batch file " << BatchFile << "..." << endl;
    FILE* f = fopen (BatchFile.c_str(), "r");
    if (!f)
    {
    	cout << "ERROR: Cannot access batch file." << endl;
        return;
    }
    
    char *filename, *adapterboard, *testertype;  
    char buff[1024];
    int translated = 0;
    int skipped = 0;
    while (fgets (buff, 1023, f))
    {
        int len = strlen(buff);
        buff[--len] = 0;
        
        // Get tokens        
    	filename = strtok (buff, " \t");
    	adapterboard = strtok (NULL, " \t");
    	testertype = strtok (NULL, " \t");

        // Translate the adapterboard
        InputFile = OutputFile = (filename) ? filename: "";
        AdapterBoard = (adapterboard)? adapterboard: "";
        TesterType = (testertype) ? testertype: "";
        switch (SingleMode()) 
        {
        	case 0: return;
            case 1: 
            	translated++;
                break;
            case 2: 
            	skipped++;
                break;
        }
    }    
    cout << "Translated " << translated << " and skipped " << skipped << " adapterboards." << endl;
	cout << "Done." << endl;
}

void PrintSupportedResourceTypes()
{
    cout << "Supported resource types for DMD:" << endl;
	CreateDMDResourceTranslators();
	vector<RESOURCE_TRANSLATOR*>::iterator iter;
    for (iter = ResourceTranslators.begin(); iter != ResourceTranslators.end(); ++iter)
   		for (unsigned index = 0; index < (*iter)->GetResourceTypeCount(); ++index)
	    	cout << "\t" << (*iter)->GetResourceTypeName(index) << endl;
	DeleteResourceTranslators();

    cout << "Supported resource types for DMDx/DxV:" << endl;
	CreateDMDxResourceTranslators();
    for (iter = ResourceTranslators.begin(); iter != ResourceTranslators.end(); ++iter)
   		for (unsigned index = 0; index < (*iter)->GetResourceTypeCount(); ++index)
	    	cout << "\t" << (*iter)->GetResourceTypeName(index) << endl;
	DeleteResourceTranslators();

    cout << "Supported resource types for X:" << endl;
	CreateEXResourceTranslators();
    for (iter = ResourceTranslators.begin(); iter != ResourceTranslators.end(); ++iter)
   		for (unsigned index = 0; index < (*iter)->GetResourceTypeCount(); ++index)
	    	cout << "\t" << (*iter)->GetResourceTypeName(index) << endl;
	DeleteResourceTranslators();
    cout << "The above DIBU resources are registered on X in support of NULL pins for ported programs." << endl;
}

void PrintHelp()
{
    cout << "Adapter board resource translator" << endl;
    cout << "Translates legacy resource names to the Slot<s>.<prefix>_<c>_<suffix> format." << endl;
    cout << "Usage: abt [switches]" << endl;
    cout << "-f <file name>     - input UNA or UNO file name" << endl;
    cout << "-o <file name>     - output UNA or UNO file name, the input file will be updated if -o or -e is not specified" << endl;
    cout << "-e <extension>     - produce an output file name by adding extension to the input file name" << endl;
    cout << "-a <adapter board> - name of adapterboard to translate" << endl;
    cout << "-t <tester type>   - DMDx, DxV, DMD, EX, MX, LX" << endl;
    cout << "-l <path>          - lists the UNA/UNOs below this path, their adapterboards, and a tester type guess" << endl;
    cout << "-b <file name>     - batch mode - the file can contain multiple lines like <path> <adapterboard name> <tester type>" << endl;
    cout << "-r                 - print supported resource types" << endl;
    cout << "-s <name or path>  - creates a simulator to support a given adapterboard (requires -f, -a, and -t switches)" << endl;
}

int main (int argc, char** argv)
// Parses the arguments and executes in list, batch or single mode.
{
	if (argc == 1)
    {
    	PrintHelp();
        return 0;
    }
    
    for (int i = 1; i < argc; i++)
    {
        if (!strcmp(argv[i], "-help") ||
        	!strcmp(argv[i], "-h"))
        {
            PrintHelp();
            return 0;
        }
        if (!strcmp(argv[i], "-f") && i < argc - 1)
        {
            InputFile = argv[++i];
            continue;
        }    
        if (!strcmp(argv[i], "-o") && i < argc - 1)
        {
            OutputFile = argv[++i];
            continue;
        }    
        if (!strcmp(argv[i], "-e") && i < argc - 1)
        {
            Extension = argv[++i];
            continue;
        }    
        if (!strcmp(argv[i], "-a") && i < argc - 1)
        {
            AdapterBoard = argv[++i];
            continue;
        }    
        if (!strcmp(argv[i], "-t") && i < argc - 1)
        {
            TesterType = argv[++i];
            continue;
        }    
        if (!strcmp(argv[i], "-l") && i < argc - 1)
        {
            ListPath = argv[++i];
            continue;
        }    
        if (!strcmp(argv[i], "-b") && i < argc - 1)
        {
            BatchFile = argv[++i];
            continue;
        }    
        if (!strcmp(argv[i], "-r"))
        {
            PrintSupportedResourceTypes();
            continue;
        }    
        if (!strcmp(argv[i], "-s") && i < argc - 1)
        {
            SimName = argv[++i];
            continue;
        }    
    }
    if (*(BatchFile.c_str()) != 0)
    {
    	BatchMode();
        return 1;
    }
    if (*(ListPath.c_str()) != 0)
    {
    	ListMode();
        return 1;
    }

    if (*(SimName.c_str()) != 0)
    {
    	if (SimMode() == 1)
	        return 1;
        else    
	        return 0;
    }

	// Output same as input:
    if (*(OutputFile.c_str()) == 0)
    	OutputFile = InputFile;

    if (SingleMode() == 1)
    {
		cout << "Done." << endl;
        return 1;
    }    
	return 0;            
}

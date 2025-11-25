#include <stdio.h>
#include "unit_test/LtxSutMacros.h"

using namespace std;

	string exec_file 	("$CUSTOMER_DIR/bin/abt");
	string old_una_file	("/vobs/src/tools/abt/unit_test/abt.una");
	string ref_una_file	= old_una_file + ".translated";
	string tmp_una_file	= old_una_file + ".tmp";
string sim_dir		("/vobs/src/tools/abt/unit_test/abt_sim");
string exec_dir		("/vobs/src/tools/abt/unit_test");
string ref_list_file("/vobs/src/tools/abt/unit_test/list.out");
string tmp_list_file = ref_list_file + ".tmp";
string ref_help_file("/vobs/src/tools/abt/unit_test/help.out");
string tmp_help_file = ref_help_file + ".tmp";
string ref_res_file("/vobs/src/tools/abt/unit_test/res.out");
string tmp_res_file = ref_res_file + ".tmp";
string tmp_batch_file("/vobs/src/tools/abt/unit_test/batch.tmp");
	
TEST(AdapterboardTranslation)
{
	puts ("Adapterboard translation test...");

	// Ensure the temp file is gone:
    string command = string ("rm -f ") + tmp_una_file;
	system (command.c_str());

	// Translate the DMD adapter boards:
    command = exec_file+ " -f " + old_una_file + 
    	" -o " + tmp_una_file + " -a abdmd -t DMD";
	system (command.c_str());

    command = exec_file+ " -f " + tmp_una_file + " -a abdmdsim -t DMD";
	system (command.c_str());

	// Translate the DMDx adapter boards using the batch mode:
    command = string("echo '") + 
    	tmp_una_file + " abdmdx DMDx\n" +
    	tmp_una_file + " abdmdxmix DMDx\n"+
        tmp_una_file + " abdmdxsim DMDx' > " + tmp_batch_file;
	system (command.c_str());

    command = exec_file+ " -b " + tmp_batch_file;
	system (command.c_str());

	// Translate the X adapter boards:
    command = exec_file+ " -f " + tmp_una_file + " -a abex -t EX";
	system (command.c_str());

    command = exec_file+ " -f " + tmp_una_file + " -a abmx -t MX";
	system (command.c_str());
    
    command = exec_file+ " -f " + tmp_una_file + " -a abexsim -t EX";
	system (command.c_str());

    command = exec_file+ " -f " + tmp_una_file + " -a abexrf32sim -t EX";
	system (command.c_str());

    command = exec_file+ " -f " + tmp_una_file + " -a abmxsim -t MX";
	system (command.c_str());

    command = exec_file+ " -f " + tmp_una_file + " -a abmxrf32sim -t MX";
	system (command.c_str());

    command = exec_file+ " -f " + tmp_una_file + " -a ablxsim -t LX";
	system (command.c_str());

    // Compare the translated tmp file with the reference:
    command = string("cmp -s ") + tmp_una_file + " " + ref_una_file;
	CHECK_EQUAL(0, system (command.c_str()));
}		                        

TEST(DMDSimulatorGeneration)
{
	puts ("DMD simulator generation test...");

    // Ensure the temp sim is gone:
    string command = string ("rm -R -f ") + sim_dir;
    system (command.c_str());
    
	// Test simulator generation from legacy abdmdsim:
    command = exec_file+ " -f " + old_una_file + " -a abdmdsim -t DMD -s " + sim_dir;
	system (command.c_str());
    command = string("cmp -s ") + exec_dir + "/abdmdsim_unison_config " + sim_dir + "/pwrup/unison_config";
	CHECK_EQUAL(0, system (command.c_str()));

	// Test simulator generation from translated abdmdsim:
    command = exec_file+ " -f " + tmp_una_file + " -a abdmdsim -t DMD -s " + sim_dir;
	system (command.c_str());
    command = string("cmp -s ") + exec_dir + "/abdmdsim_unison_config " + sim_dir + "/pwrup/unison_config";
	CHECK_EQUAL(0, system (command.c_str()));
}		                        
  
TEST(DMDxSimulatorGeneration)
{
	puts ("DMDx simulator generation test...");

    // Ensure the temp sim is gone:
    string command = string ("rm -R -f ") + sim_dir;
    system (command.c_str());
    
	// Test simulator generation from legacy abdmdxsim:
    command = exec_file+ " -f " + old_una_file + " -a abdmdxsim -t DMDx -s " + sim_dir;
	system (command.c_str());
    command = string("cmp -s ") + exec_dir + "/abdmdxsim_unison_config " + sim_dir + "/pwrup/unison_config";
	CHECK_EQUAL(0, system (command.c_str()));

	// Test simulator generation from translated abdmdxsim:
    command = exec_file+ " -f " + tmp_una_file + " -a abdmdxsim -t DMDx -s " + sim_dir;
	system (command.c_str());
    command = string("cmp -s ") + exec_dir + "/abdmdxsim_unison_config " + sim_dir + "/pwrup/unison_config";
	CHECK_EQUAL(0, system (command.c_str()));
}		                        
  
TEST(DXVSimulatorGeneration)
{
	puts ("DxV simulator generation test...");

    // Ensure the temp sim is gone:
    string command = string ("rm -R -f ") + sim_dir;
    system (command.c_str());
    
	// Test simulator generation from abdxvsim:
    command = exec_file+ " -f " + tmp_una_file + " -a abdxvsim -t DxV -s " + sim_dir;
	system (command.c_str());
    command = string("cmp -s ") + exec_dir + "/abdxvsim_unison_config " + sim_dir + "/pwrup/unison_config";
	CHECK_EQUAL(0, system (command.c_str()));
}		                        

TEST(EXSimulatorGeneration)
{
	puts ("EX simulator generation test...");

    // Ensure the temp sim is gone:
    string command = string ("rm -R -f ") + sim_dir;
    system (command.c_str());
    
	// Test simulator generation from legacy abexsim:
    command = exec_file+ " -f " + old_una_file + " -a abexsim -t EX -s " + sim_dir;
	system (command.c_str());
    command = string("cmp -s ") + exec_dir + "/abexsim_sys_pwr_up " + sim_dir + "/pwrup/sys_pwr_up";
	CHECK_EQUAL(0, system (command.c_str()));
    command = string("cmp -s ") + exec_dir + "/abexsim_user_config " + sim_dir + "/pwrup/user_config";
	CHECK_EQUAL(0, system (command.c_str()));
    command = string("cmp -s ") + exec_dir + "/abexsim_unison_config " + sim_dir + "/pwrup/unison_config";
	CHECK_EQUAL(0, system (command.c_str()));

	// Test simulator generation from translated abexsim:
    command = exec_file+ " -f " + tmp_una_file + " -a abexsim -t EX -s " + sim_dir;
	system (command.c_str());
    command = string("cmp -s ") + exec_dir + "/abexsim_sys_pwr_up " + sim_dir + "/pwrup/sys_pwr_up";
	CHECK_EQUAL(0, system (command.c_str()));
    command = string("cmp -s ") + exec_dir + "/abexsim_user_config " + sim_dir + "/pwrup/user_config";
	CHECK_EQUAL(0, system (command.c_str()));
    command = string("cmp -s ") + exec_dir + "/abexsim_unison_config " + sim_dir + "/pwrup/unison_config";
	CHECK_EQUAL(0, system (command.c_str()));

	// Test simulator generation from legacy abexrf32sim:
    command = exec_file+ " -f " + old_una_file + " -a abexrf32sim -t EX -s " + sim_dir;
	system (command.c_str());
    command = string("cmp -s ") + exec_dir + "/abexrf32sim_unison_config " + sim_dir + "/pwrup/unison_config";
	CHECK_EQUAL(0, system (command.c_str()));

	// Test simulator generation from translated abexrf32sim:
    command = exec_file+ " -f " + tmp_una_file + " -a abexrf32sim -t EX -s " + sim_dir;
	system (command.c_str());
    command = string("cmp -s ") + exec_dir + "/abexrf32sim_unison_config " + sim_dir + "/pwrup/unison_config";
	CHECK_EQUAL(0, system (command.c_str()));
}		                        
  
TEST(MXSimulatorGeneration)
{
	puts ("MX simulator generation test...");

    // Ensure the temp sim is gone:
    string command = string ("rm -R -f ") + sim_dir;
    system (command.c_str());
    
	// Test simulator generation from legacy abmxsim:
    command = exec_file+ " -f " + old_una_file + " -a abmxsim -t MX -s " + sim_dir;
	system (command.c_str());
    command = string("cmp -s ") + exec_dir + "/abmxsim_sys_pwr_up " + sim_dir + "/pwrup/sys_pwr_up";
	CHECK_EQUAL(0, system (command.c_str()));
    command = string("cmp -s ") + exec_dir + "/abmxsim_user_config " + sim_dir + "/pwrup/user_config";
	CHECK_EQUAL(0, system (command.c_str()));
    command = string("cmp -s ") + exec_dir + "/abmxsim_unison_config " + sim_dir + "/pwrup/unison_config";
	CHECK_EQUAL(0, system (command.c_str()));

	// Test simulator generation from translated abmxsim:
    command = exec_file+ " -f " + tmp_una_file + " -a abmxsim -t MX -s " + sim_dir;
	system (command.c_str());
    command = string("cmp -s ") + exec_dir + "/abmxsim_sys_pwr_up " + sim_dir + "/pwrup/sys_pwr_up";
	CHECK_EQUAL(0, system (command.c_str()));
    command = string("cmp -s ") + exec_dir + "/abmxsim_user_config " + sim_dir + "/pwrup/user_config";
	CHECK_EQUAL(0, system (command.c_str()));
    command = string("cmp -s ") + exec_dir + "/abmxsim_unison_config " + sim_dir + "/pwrup/unison_config";
	CHECK_EQUAL(0, system (command.c_str()));

	// Test simulator generation from legacy abmxrf32sim:
    command = exec_file+ " -f " + old_una_file + " -a abmxrf32sim -t MX -s " + sim_dir;
	system (command.c_str());
    command = string("cmp -s ") + exec_dir + "/abmxrf32sim_unison_config " + sim_dir + "/pwrup/unison_config";
	CHECK_EQUAL(0, system (command.c_str()));

	// Test simulator generation from translated abmxrf32sim:
    command = exec_file+ " -f " + tmp_una_file + " -a abmxrf32sim -t MX -s " + sim_dir;
	system (command.c_str());
    command = string("cmp -s ") + exec_dir + "/abmxrf32sim_unison_config " + sim_dir + "/pwrup/unison_config";
	CHECK_EQUAL(0, system (command.c_str()));
}		                        
  
TEST(LXSimulatorGeneration)
{
	puts ("LX simulator generation test...");

    // Ensure the temp sim is gone:
    string command = string ("rm -R -f ") + sim_dir;
    system (command.c_str());
    
	// Test simulator generation from legacy ablxsim:
    command = exec_file+ " -f " + old_una_file + " -a ablxsim -t LX -s " + sim_dir;
	system (command.c_str());
    command = string("cmp -s ") + exec_dir + "/ablxsim_sys_pwr_up " + sim_dir + "/pwrup/sys_pwr_up";
	CHECK_EQUAL(0, system (command.c_str()));
    command = string("cmp -s ") + exec_dir + "/ablxsim_user_config " + sim_dir + "/pwrup/user_config";
	CHECK_EQUAL(0, system (command.c_str()));
    command = string("cmp -s ") + exec_dir + "/ablxsim_unison_config " + sim_dir + "/pwrup/unison_config";
	CHECK_EQUAL(0, system (command.c_str()));

	// Test simulator generation from translated ablxsim:
    command = exec_file+ " -f " + tmp_una_file + " -a ablxsim -t LX -s " + sim_dir;
	system (command.c_str());
    command = string("cmp -s ") + exec_dir + "/ablxsim_sys_pwr_up " + sim_dir + "/pwrup/sys_pwr_up";
	CHECK_EQUAL(0, system (command.c_str()));
    command = string("cmp -s ") + exec_dir + "/ablxsim_user_config " + sim_dir + "/pwrup/user_config";
	CHECK_EQUAL(0, system (command.c_str()));
    command = string("cmp -s ") + exec_dir + "/ablxsim_unison_config " + sim_dir + "/pwrup/unison_config";
	CHECK_EQUAL(0, system (command.c_str()));
}		                        
  
TEST(HelpTest)
{
	puts ("Help test...");

    string command = exec_file + " > " + tmp_help_file;
	system (command.c_str());

    command = string("cmp -s ") + ref_help_file + " " + tmp_help_file;
	CHECK_EQUAL(0, system (command.c_str()));
}


TEST(ResourcePrintTest)
{
	puts ("Resource print test...");

    string command = exec_file + " -r > " + tmp_res_file;
	system (command.c_str());

    command = string("cmp -s ") + ref_res_file + " " + tmp_res_file;
	CHECK_EQUAL(0, system (command.c_str()));
}

TEST(ListModeTest)
{
	puts ("List mode test...");

    string command = exec_file + " -l " + exec_dir + 
    	" | grep -v linux > " + tmp_list_file;
	system (command.c_str());

    command = string("cmp -s ") + ref_list_file + " " + tmp_list_file;
	CHECK_EQUAL(0, system (command.c_str()));
}

TEST(Cleanup)
{
	puts ("Cleanup...");

	// Remove the temp files:
    string command = string ("rm -f ") + tmp_una_file + 
    				" " + tmp_list_file + 
    				" " + tmp_help_file + 
    				" " + tmp_batch_file + 
                    " " + tmp_res_file;
	system (command.c_str());
    
	// Remove the temp simulator:
    command = string ("rm -R -f ") + sim_dir;
    system (command.c_str());
}		                        

SIMPLE_RUN_ALL();

#!/usr/bin/perl -W 

#
# This script runs OMNI and MC diags all at once. 
# It is created for manufacturing technicians who
# do not want to run the diags one by one.
#
# It should be run from the command line of a 
# Linux window in $DMD/bin directory. 
#
# This script will show each diag's name followed
# by a pass/fail status. All output goes to a  
# text file called "all_diag_result" which
# is located in $DMD/bin directory. 
#
# Author: Lisa Xiang
#

# 2005-MAY-11:  Disable all mc_* diags until they have been revised
#               to work with CinC firmware.    BJW

$total_test_count = 0;
$pass_test_count = 0;
$fail_test_count = 0;

#setenv NOPASS
$ENV{"NOPASS"} = 1;

open(ADR, ">all_diag_result"); 
$timestamp = `date`;
print ADR "$timestamp";
print ADR "\nThis script runs OMNI and MC diags.\n";
run_init();
# The following diagnostic has been integrated into SPE controller.
# run_test("omni_regmem");
# mc_regmem moved to SPE controller.
# run_test("mc_regmem");
# The following diagnostic has been integrated into SPE controller.
# run_test("dram_burst");
#run_test("mc_dram_retn");
run_init();
run_pipecal();
# The following diagnostic has been integrated into SPE controller.
# run_test("drive_fmt");
run_init();
run_pipecal();
# The following diagnostic has been integrated into SPE controller.
# run_test("branch_sf p 10");
# run_test("branch_sf p 20");
# The following diagnostic has been integrated into SPE controller.
# run_test("branch_scf");
# The following diagnostic has been integrated into SPE controller.
# run_test("hist_always");
# The following "mc*" diagnostics need to be revised for the
# Dpin96 rev C firmware.  Some of these have also been integrated
# into the SPE controller.
#run_test("mc_tset");
#run_test("mc_fset_xor");
#run_test("mc_stv_ignf");
#run_test("mc_chan_data");
#run_test("mc_branch_rpt");
#run_test("mc_prime");
#run_test("mc_hidden_rld p 11 v 8388608");
#run_test("mc_fc_chan_data");
#run_test("mc_fc_capture_all");
#run_test("mc_fc_capture_sel");
#run_test("mc_fc_stil");
#run_test("mc_fc_deep p 11 v 1048576");
summary();
$timestamp = `date`;
print ADR "\n$timestamp";
close(ADR);

sub run_init {
        print ADR "\ncaldiag_init";
        system("caldiag_init");
}

sub run_pipecal {
        print ADR "\ndmd_cal";
        system("dmd_cal");
}

sub run_test {
        print ADR "\n$_[0]: ";
        system("$_[0]");
        check_test_result();
}

sub check_test_result {
        open(DATALOG, "f_out"); 
        $total_test_count++;
        while (<DATALOG>) {
	        if ((/\*\*FAIL\*\*/) || (/\(FAIL\)/)) {
                        $fail_test_count++;
                        print ADR "Fail";
                        close(DATALOG);
                        return;
                }
        } 
        $pass_test_count++;
        print ADR "Pass";
        close(DATALOG);
        return;
}

sub summary {
        print "\n\nSummary:";
        print "\nTotal Diags Run = ", $total_test_count;
        print "\nTotal Passes = ", $pass_test_count;
        print "\nTotal Fails = ", $fail_test_count, "\n";
        print "\nResults are recorded in file \"all_diag_result\".\n";

        print ADR "\n\nSummary:";
        print ADR "\nTotal Diags Run = ", $total_test_count;
        print ADR "\nTotal Passes = ", $pass_test_count;
        print ADR "\nTotal Fails = ", $fail_test_count, "\n";
}

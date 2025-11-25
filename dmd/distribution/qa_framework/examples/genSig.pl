#!/usr/bin/perl

open SIGFILE, ">", "dut_test.sig" or die $!;
open STILFILE, ">", "dut_test_signals.stil" or die $!;

$channels = 95;
$sites = 9;

print SIGFILE "SIGMAP 1.00 { }\n\n";

print SIGFILE "Header {\n";
print SIGFILE "\tTitle \"\"\;\n";
print SIGFILE "\tDate \"\"\;\n";
print SIGFILE "}\n";
print SIGFILE "SigMap {\n";
print SIGFILE "SiteCount = $sites\;\n";
for ($chan = 0; $chan <= $channels; $chan++) {
	printf SIGFILE "Signal \"CH%02d\" {\n", $chan;
		for ($site = 0; $site < $sites ;$site++) {
			printf SIGFILE "S %d { R \"DPIN96_%d\"; C %02d; }\n", $site, $site, $chan;
		}
	print SIGFILE "} // Signal\n";
}

print SIGFILE "} // SigMap\n";

print STILFILE "STIL 1.0\;\n\n";
print STILFILE "Signals {\n";


for ($chan = 0; $chan <= $channels; $chan++) {
	printf STILFILE "  CH%02d Out\;\n", $chan;
}
print STILFILE "}\n\n";
print STILFILE "SignalGroups {\n";
print STILFILE "    all = \'";
$chan = 0;
printf STILFILE "CH%02d ", $chan;
for ($chan = 1; $chan <= $channels; $chan++) {
	printf STILFILE "+ CH%02d ", $chan;
}
print STILFILE "\'\;\n";
print STILFILE "}\n";


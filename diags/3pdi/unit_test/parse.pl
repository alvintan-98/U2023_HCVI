#!/et/sw/bin/perl -w

################################################################
# Script:
#   parse.pl
# Purpose:
#   Prepare the DcvApiGenericDlogEUT unit test output files for comparison vs the gold files.
# Algorithm:
# - Replace date and time entries wihh literal "DAY MON DD HH:MM:SS YYYY"
# - Replace the host name (cpu or tester name) with "CPU_NAME"
# - Replace the Software version with "SOFTWARE_VERSION"
#################################################################

while (<STDIN>)
{
	# Remove time-stamps from either the Ascii (Dataviewer) output, or the stlist output.
	# Time-stamps have the following format: whitespace followed by
	# 3-char day, followed by 3-char month name, followed by 1-2 digital day,
	# followed by time in the format HH:MM:SS, followed by the year (2-4 digits),
	# followed by any amount of whitespace.	
	s/\w{3} \w{3} {1,2}\d{1,2} {1,2}\d{1,2}:\d\d:\d\d \d\d\d\d/DAY MON DD HH:MM:SS YYYY/;

	# Remove the CPU_NAME and S/W version from the stlist output:
	s/Tester Node Name:\s*\S*/Tester Node Name:          CPU_NAME/;
	s/Software Version:\s*\S*/Software Version:          SOFTWARE_VERSION/;
	# Remove the CPU_NAME and S/W version from the dataviewer output:
	s/^Software Revision   .*/Software Revision   SOFTWARE_VERSION/;
	s/^Host Name           .*/Host Name           CPU_NAME/;
	s/^Build Number        .*/Build Number        BUILD_NUMBER/;

	print $_;	
	next;
}

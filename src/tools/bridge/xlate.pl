# *SCCS = "@(#) 5/13/93 7.1 xlate.pl LTX"
# -------------------------------------------------------------------------
# File name: xlate.pl
# Purpose: Process the TranslationTable .dump routines
# History:
#	03/24/93 -tt- Original program
# -------------------------------------------------------------------------

$xlate_file = @ARGV[0];
open (XLATE_FILE, $xlate_file) || die "couldn't open source file: $xlate_file \n";
$/ = "@@@@";
$buff = <XLATE_FILE>;
$buff =~ s/ *Number of minors = \d+\n//g;
$buff =~ s/\n *\d+ *\n/\n/g;
$buff =~ s/ *Marker Order[^\n]*\n//g;
$buff =~ s/\n+/\n/g;
$buff =~ s/ *Mcm_/Attrs: Mcm_/g;
$buff =~ s/\n *0 - /\nEvents: /g;
$buff =~ s/\n *\d+ - / /g;
$buff =~ s/\n([^(Attrs|Events)])/\nInfo: $1/g;
$buff =~ s/^/Info: /;
$buff =~ s/ *NOP/.0/g;
# drive translation
$buff =~ s/ *FTDT1/.1/g;
$buff =~ s/ *FTDT2/.2/g;
$buff =~ s/ *FTDT3/.3/g;
$buff =~ s/ *FTDT4/.4/g;
$buff =~ s/ *DT1_DT2/.12/g;
$buff =~ s/ *DT1_DT2_DT3/.123/g;
$buff =~ s/ *DT1_DT2_DT4/.124/g;
$buff =~ s/ *DT1_DT3/.13/g;
$buff =~ s/ *DT2_DT4/.24/g;
$buff =~ s/ *DT1_DT4/.14/g;
$buff =~ s/ *DT2_DT3/.23/g;
$buff =~ s/ *CGDEL/.d/g;
$buff =~ s/ *CGWID/.w/g;
$buff =~ s/ *CGPER/.p/g;
# compare translation
$buff =~ s/ *RECT1/.5/g;
$buff =~ s/ *RECT2/.6/g;
$buff =~ s/ *CT1_CT2/.56/g;
$buff =~ s/_/ /g;
print $buff;


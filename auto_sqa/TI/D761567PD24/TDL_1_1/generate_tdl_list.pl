#!/bin/perl

my $CDP_FILE_LIST_DIR     = "./CDP_snapshot_files/";
my $CONFIG_FILE           = "${CDP_FILE_LIST_DIR}config";
my $today=`date | awk \'{print \"_\"\$3\$2\$6}\'`;chomp $today;
my $old_jazz_tdl_list=`ls -1rt jazz_tdl_list* | tail -n 1`;chomp $old_jazz_tdl_list;
my $TYPE = 0;
my $NAME = 1;
my $REV  = 2;
my $DATE = 26;
my $user0,$date0,$date0_index,@data0,$cdp0=$ARGV[0];




# read the config file to extract the project and the mails.
open(CONFIG,"<$CONFIG_FILE") || die "Can't open $CONFIG_FILE file.\nPlease create one with this syntax:\nPROGRAM_RELEASE=ProgramRelease selected under CDP\nMAIL=your email\nMAIL=another email\n";
while(($type,$var)=split(/=/,<CONFIG>)){
	chomp $var;
	if($type eq "PROGRAM_RELEASE") {$PROGRAM_RELEASE=$var;}
	if($type eq "MAIL") {push @mails,$var;}
}
$mail_txt="@mails"; # convert to string.
close(CONFIG);




($user0,$date0,@data0)=&parse_cdp_file($cdp0) if($cdp0 ne "");;
#&print_data($user0,$date0,@data0);




open(JAZZ,"> jazz_tdl_list$today") || die "Can't create jazz_tdl_list$today";

my $path=`pwd`;chomp $path;
open(FILES,"ls */latest/*gz */latest/*tdl 2> /dev/null |");
$i=0;
while ($file=<FILES>) {
	$basename=`basename $file`;chomp $basename;
	@test=split(/_|\./,$basename);
	#print "[TEST=@test]\n";
	print JAZZ "${path}/${file}";
	for($j=0;$j<$#test+1;$j++) {
		$PARAM[$i][$j]=$test[$j];
	}
	$i++;
}
close(FILES);

close(JAZZ);

#for($j=0;$j<$#PARAM+1;$j++) {
#	print "===> $PARAM[$j][2] $PARAM[$j][3] $PARAM[$j][4]\n";
#}

for($i=0;$i<$#data0+1;$i++) {
	$find=0;
	$revision=$data0[$i][$REV];
	$revision=~s/\.//;
	for($j=0;$j<$#PARAM+1;$j++) {
		#print "|$PARAM[$j][2]| |$PARAM[$j][3]| |$PARAM[$j][4]|  ==??== |$data0[$i][$TYPE]| |$data0[$i][$NAME]| |$data0[$i][$REV]|\n"; 
		if( ($data0[$i][$TYPE] eq $PARAM[$j][2]) && ($data0[$i][$NAME] eq $PARAM[$j][3]) && ($revision eq  $PARAM[$j][4]) ) {
			$find=1;
			#print "FOUND $PARAM[$j][2] $PARAM[$j][3]   $PARAM[$j][4]|  ==??==  $data0[$i][$TYPE]   $data0[$i][$NAME]   $data0[$i][$REV]\n"; 
		}
	}
	print "!!! WARNING !!! Pattern in CDP but not in ./TDL/xxx/latest/:   $data0[$i][$TYPE]   $data0[$i][$NAME]   $data0[$i][$REV]\n" if($find==0);
}

`mkdir -p $CDP_FILE_LIST_DIR/old_jazz_tdl_list/`;
print "tkdiff $old_jazz_tdl_list jazz_tdl_list$today\n";
`tkdiff $old_jazz_tdl_list jazz_tdl_list$today`;
print "LEGEND:\n\t> jazz_tdl_list$today\n\t< $old_jazz_tdl_list\n";
print `diff $old_jazz_tdl_list jazz_tdl_list$today`;
print "mv $old_jazz_tdl_list $CDP_FILE_LIST_DIR/old_jazz_tdl_list/\n";
`mv $old_jazz_tdl_list $CDP_FILE_LIST_DIR/old_jazz_tdl_list/`;



########## SAME AS check_new_tdls ##########


#only for debug.
sub print_data {
	my $user=shift @_;
	my $date=shift @_;
	my @data=@_;
	
	print "USER = $user\n";
	print "DATE = $date";
	
	for($i=0;$i<$#data+1;$i++) {
		print "\n";
		print "TYPE =$data[$i][$TYPE]\n";
		print "NAME =$data[$i][$NAME]\n";
		print "REV  =$data[$i][$REV]\n";
		print "DATE =$data[$i][$DATE]\n";	
	}
	print "\n";
}





sub parse_cdp_file {
	
	#print "================= @_[0] =================\n";
	
	`/usr/bin/dos2unix @_[0] @_[0]`;			# convert the file for unix as it was created under dos.
	
	open(CDP,"< @_[0]") || die "Can't open @_[0]\n";	# open the cdp snapshot file.
	
	my $status=0;
	my $param_index=0;
	my $header_index=0;
	my $tdl_index=0;
	my @header;
	my @data;
	my $user;
	my $date;
	while($line=<CDP>){									# for each lines
		if($line=~/-----/) {$status++;next;}						# if the line contains "---", enter in the file description.
												# if it's the second times, go to the header section.
		if($status==1){									# read the file description
			if($line=~/TDL TI PE Zone   (.*)/) {$user=$1;}				# the user name
			if($line=~/CDT/) {$date=$line;}						# and the date when the report has been created.
			next;
		}
		if($status==2){									# Header reader.
			if($line=~/$PROGRAM_RELEASE/){$status++;next;}				# if the line contains the program release, go to the tdl section.
			if($tdl_index!=0) {next;}						# do not read the header if it has already been read.
			$header[$header_index]=$line;						# read the header.
			$header_index++;							#
		}
		if($status==3){									# Tdl reader.
			if($line=~/$PROGRAM_RELEASE/){$tdl_index++;$param_index=0;next;}	# go to the next tdl
			if($line=~/ProgramRelease/){$status--;$tdl_index++;$param_index=0;next;}# if there is a header section, go back to it
			chomp($line);								# remove the \n
			$line=~s/ //g;								# remove extra spaces from the line
			$data[$tdl_index][$param_index]="$line";				# record the variable.
			#print "$tdl_index\($param_index\): $line\n";				# 
			$param_index++;								# go to the next parameter.
		}
	}
	
	close(CDP);
	return ($user,$date,@data);
}

sub print_usage {
	print "usage: $0 <old_file> <new_file>\n";
	print "  Description: This script helps to highlight new releases under CDP.\n";
	print "               It compares 2 different CDP snapshot (<old_file> & <new_file>)";
	print "  How to create a CDP snapshot?\n";
	print "     Go to TDP TI PE zone, select the Program Release you want (ex: RAPIDO_v1.00).\n";
	print "     Select Zone TDL to only have \"release to PE tds\" and then click the print icon.\n";
	print "     Use Ctrl+A to select all the text, copy and save it to the file.\n";
	print "  This script require a ${CONFIG_FILE} file with this syntax:\n     PROGRAM_RELEASE=ProgramRelease selected under CDP\n     MAIL=your email\n     MAIL=another email\n";
	exit 0;
}

#!/usr/bin/perl -w
#
#AUTHOR :  Akochi Agunwamba
#DATE   :  09/02/2002
#
#MODIFICATIONS:  Name      Date          Action
#                grivera   09/22/2003    Check for Incomplete status as well
#		 grivera   10/30/2003    Ignoring errors in doc subsystem.
#                alam      06/03/2003    Ignoring AUTO_SQA errors as well.
#                alam      05/26/2003    Modified to ignore ART errors.
#                akochi    09/02/2002    Created


#***************************************************************
# Rudimentary check that verifies if a build completed with no errors. It depends on the existence of the policy that:
#     If /opt/ltx/releases/<BUILD_NAME>/sun4/BuildOK file exists, then BUILD_NAME has no errors
#     else, we need to check the build status to determine if this is really a bad build or still a good build
# It takes the build in question as an arguement
sub IsBuildOK
{
    my ($buildname) = @_;
    my ($build_has_code_err, $doc_err_code, $entire_build_completed, $cadence_build_finished) = (0, 0, 0, 0);

    #The patterns the indicate build status
    my $subsys_err_pattern = "Error|ERROR|Incomplete";
    my $cad_build_finished_pattern = "CADENCE build finished";
    my $build_completed_pattern = "Build Completed";
    my $sqa_pattern = "ART|AUTO_SQA";
    #The pattern that indicates the doc subsystem. 
    #SUBSYTEM is misspelled in the outputbeing verified
    my $doc_error_pattern = "SUBSYTEM\:  doc";
    my $next_sbsystem_pattern = "SUBSYTEM\:";

    my ($status, $line, $buildOKfile);

    #If the buildOKfile exists, then we have a good build, else more testing is needed before we can conclude

    $buildOKfile = "/opt/ltx/releases/$buildname/sun4/BuildOK";

    if(-e $buildOKfile)
    {
	print "Build $buildname is a GOOD build\n";
	return 1;
    }
    else
    {
	#Get the build status for the build
	@status = `/user/scm/public_html/BuildAdmin/GetStatus.ksh $buildname`;
	foreach $line (@status)
	{	  
	    #if we have reached the next subsystem after the doc subsystem
	    #we reset doc_error_code and no longer ignore errors
	    if(($line=~m/($next_sbsystem_pattern)/) && $doc_err_code)
	    {
	    	$doc_err_code = 0;
	    }
	    
	    #set doc_err_code to ignore errors withing the doc subsystem
	    if($line=~m/($doc_error_pattern)/)
	    {
	    	$doc_err_code = 1;
	    }
	    
	    if(($line=~m/($subsys_err_pattern)/) && !($line=~m/($sqa_pattern)/) && !$doc_err_code)
	    {

		$build_has_code_err = 1;
	        
	    }
	    elsif($line=~m/$cad_build_finished_pattern/)
	    {
		$cadence_build_finished = 1;
	    }
	    elsif($line=~m/$build_completed_pattern/)
	    {
		$entire_build_completed = 1;
	    }
	}

	if($build_has_code_err)
	{
	    print "Build $buildname is a BAD build\n";
	    return 0;
	}
	else
	{
	    unless($cadence_build_finished && $entire_build_completed)
	    {
		print "Build $buildname is a BAD build\n";
		return 0;
		
	    }
	}

	#If we did not find any indications of errors in the output of the status script, we have a good build
	# inspite of the absence of a BuildOK file
	print "Build $buildname is a GOOD build\n";
	return 1;
#	exit(1);		
    }
}



#***************************************************************


# Rudimentary check that verifies if a build exists
# It takes the build in question as an arguement
sub DoesBuildExist
{
    my $buildname = shift;

    $_ = "/opt/ltx/releases/$buildname";

    unless(-e $_)
    {
	printf("$buildname build does not EXIST\n"); 
	return 0;
#	exit(1);
    }   
}




#***************************************************************
# parse command line arguments
sub ParseArgs
{
#    printf("1st : %s\t 2nd : %s\t3rd : %s\n\n",$_[0], $_[1], $_[2] );
#    printf("The index of the last arguement is : %d\n", $#_);

    if($#_  == -1)# || $#_ > 0)
    { 
        &PrintHelp; 
        exit(0);
    }

 #   if($_[0]=~m/h/)
#      { 
#          &PrintHelp; 
#          exit(0);
#      }
#  

    # Work on the list of arguements
    while(@_)
    {
	my $buildname = shift(@_);
	chomp($buildname);
	# Check if the build exists
	$buildExists = &DoesBuildExist($buildname);
	
	if($buildExists) #{exit(1)}
	{
	    &IsBuildOK($buildname);
	}
    }

    exit(0);
}



#***************************************************************

sub PrintHelp
{
  print "\nUsage: IsBuildOK.pl <BUILD_NAME BUILD_NAME ... BUILD_NAME>\n";
  print "\tfor exmaple: IsBuildOK.pl R10_9_0.WW0827 DSP.WW0902 R10_9_0.WW0825 R10_9_0.WW0830 R10.8.4.2 R10.8.4.3 \n\n";
  exit(1); 
}

&ParseArgs(@ARGV);

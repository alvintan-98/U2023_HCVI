#! /usr/bin/perl -w
use Cwd;

$|=1;
use strict; # Force strict enforcement of variable checking


my $doVobCopy = 1;       # copy the tars from the vobs and decompress. Move the various files to where they need to be.
my $doConfig = 1; 	    # run the configure command after the copy.
my $doInstallDir = "";
my $buildDir = "";
my $doCompiler = "CC=gcc CXX=g++";       # the default compiler is now gcc4, but wx doesn't realize this
my $doDebug = "" ;         # no debug statement
my $doMake = 1;            # make once you've configured
my $doPropGrid = 0;        # don't do separate propgrid
my $doAui = 0;                # don't do separate aui
my $doSheet = 0;             # don't do separate sheet
my $doPatches = 1;        #add patches to the wx directories
my $centOS = "1.1.1"; 	   #centos version number


$centOS = `uname -r | cut -d- -f1`;
chop $centOS;

my $current_dir = getcwd;
$buildDir = "$current_dir";

print "my current dir is $current_dir \n";

my @copy_of_args = @ARGV;

## ok, this isn't fully tested. I've only ever tried setting prefix first. I can see right now the following code is wrong
## however, the goal right now is to just get the binaries for 412. This makewx script is just a helper. If you have time
## knowledge and willpower, have at it.

foreach my $parameter (@ARGV) {

	shift @copy_of_args;
	if ($parameter eq "-prefix") {
	 	
	 	$doInstallDir = shift @copy_of_args;
		
		print "$parameter  $doInstallDir\n";
	}
	elsif ($parameter eq "-vob") {
	 	$doVobCopy = 0;
	}
	elsif ($parameter eq "-make")
	{
		$doMake = 0;
	}
	elsif ($parameter eq "-config")
	{
		$doConfig = 0;
	}
	elsif ($parameter eq "-gcc32")
	{
	       
		$doCompiler = "CC=gcc32 CXX=g++32";  # use for CentOS 3.8
	}	
	elsif ($parameter eq "-gcc4")
	{
		$doCompiler = "CC=gcc4 CXX=g++4"; # use for CentOS 4.6
	}
	elsif ($parameter eq "-g")
	{
		$doDebug = "--disable-optimise  --enable-debug_info LOCAL_CFLAGS=-g";
		$ENV{LOCAL_CFLAGS} = "-g";
	}
	elsif ($parameter eq "-propgrid")
	{
	       $doPropGrid = 1;
	}
	elsif ($parameter eq "-aui")
	{
	       $doAui = 1;
	}
	elsif ($parameter eq "-sheet")
	{
	       $doSheet = 1;
	}	
	elsif 	($parameter eq "-help")
	{
	      die "usage: makewx.pl -prefix <non vob install directory> [-gcc3, -gcc4, -g]\n";
	}	
}

if ($doVobCopy == 0 && !defined($ENV{WX_BUILD_DIR} )) {
	if (-e "$current_dir/wxGTK-2.8.9") {
		$ENV{WX_BUILD_DIR}  = "$current_dir/wxGTK-2.8.9";
	}
}
if ($doInstallDir eq "" && $doVobCopy == 0 || $doVobCopy == 0 && !defined($ENV{WX_BUILD_DIR} )) {
	die "usage: makewx.pl -prefix <non vob install directory> [-gcc3, -gcc4, -g]\n";
}

if ($doVobCopy)
{
	$ENV{WX_BUILD_DIR} = "$current_dir/wxGTK-2.8.9";
	$buildDir = $ENV{WX_BUILD_DIR};
	
	# first copy to the files into the current directory.
	 `cp -v /vobs/vendor/wx/wxGTK-2.8.9+.tar.gz .`;
 
	 # now unzip them
	 `gunzip -v wxGTK-2.8.9+.tar.gz`;
	
	 
	 # now untar them
	print "extracting ... wxGTK-2.8.9+.tar\n";
	 `tar xf wxGTK-2.8.9+.tar`;

	if ($doPatches == 1)
	{
		`cp -v /vobs/vendor/wx/patches/clipbrd.cpp $buildDir/src/gtk`;
		`cp -v /vobs/vendor/wx/patches/clipbrd.h $buildDir/include/wx/gtk`;
			
		if ($centOS eq "2.6.32") # does it equal centos 6? then we need to copy the gsockgtk.cpp patch
		{
			`cp -v /vobs/vendor/wx/patches/gsockgtk.cpp $buildDir/src/gtk`;
		}
	
	} 
	if ($doPropGrid == 1)
	{
	     ## normally, we don't do this as the repackaging of wxGTK-2.8.9 will take care of this.
	     `cp -v /vobs/vendor/wx/propgrid_latest.tar.gz .`; 
	      `gunzip -v propgrid_latest.tar.gz`; 
	      print "extracting ... propgrid_latest.tar\n";
	      `tar xf  propgrid_latest.tar`; 
	      
	      #some of the packages can be dealt with by the normal wx make.
	      # copy them into the main build directory
	      
	      `cp -v ./propgrid/src/*.cpp $buildDir/contrib/src/propgrid/src`; 
	      `cp -v ./propgrid/include/*.h $buildDir/contrib/include/wx/propgrid`; 
	      `cp -v ./propgrid/Makefile.in $buildDir/contrib/src/propgrid`; 
	}
		
	if ($doAui == 1)
	{
	     ## normally, we don't do this as the repackaging of wxGTK-2.8.9 will take care of this.
	     `cp -v /vobs/vendor/wx/aui_latest.tar.gz .`; 
	     `gunzip -v aui_latest.tar.gz`; 
	     print "extracting ... aui_latest.tar\n";
	     `tar xf  aui_latest.tar`; 
	     
	      #some of the packages can be dealt with by the normal wx make.
	      # copy them into the main build directory	     
	     `cp -v ./aui+_ltxc/src/*.cpp $buildDir/src/aui`; 
	     `cp -v ./aui+_ltxc/include/*.h  $buildDir/include/wx/aui`;
	}
	
	if ($doSheet == 1)
	{
	     ## normally, we don't do this as the repackaging of wxGTK-2.8.9 will take care of this.
	      `cp -v /vobs/vendor/wx/wxsheet_latest.tar.gz .`;
	      	 # now unzip them
	 	`gunzip -v wxsheet_latest.tar.gz`;
		
	      	 print "extracting ... wxsheet_latest.tar\n";
	 	`tar xf  wxsheet_latest.tar`;
		
	      #some of the packages can be dealt with by the normal wx make.
	      # copy them into the main build directory	     
	     `cp -v ./sheet/*.cpp $buildDir/contrib/src/sheet`; 
	     `cp -v ./sheet/include/wx/sheet/*.h  $buildDir/contrib/include/wx/`;	
	     `cp -v ./sheet/Makefile.in $buildDir/contrib/src/sheet`; 	
	}
		
 	die "stopping before configuration is called\n" if ($doConfig == 0);
}

$buildDir = $ENV{WX_BUILD_DIR};

if ($doInstallDir ne "")
{
	if (!(-e $doInstallDir))
	{
		`mkdir -v $doInstallDir`;
	}
	die "$doInstallDir does not exist\n"  if (!(-e $doInstallDir)) ;
	
	$ENV{WX_INSTALL_DIR} = $doInstallDir;
	
	print "moving to $buildDir\n";
	 chdir($buildDir);
	
	print "configure $doCompiler -prefix=$doInstallDir --enable-monolithic $doDebug \n";
	`configure $doCompiler -prefix=$doInstallDir --enable-monolithic $doDebug >&1>&2`;
	
	if ($doMake == 1)
	{
		print "making the main package....\n";
		`make >&1>&2`;
	
		print "installing the main package....\n";
		`make install >&1>&2`;
		
		sleep 5;
		
		# normally I'd link this, but since things will be moved into the vobs, do a 
		# plain copy.
		`cp -v $doInstallDir/lib/wx/include/gtk2-ansi-release-2.8/wx/setup.h  $doInstallDir/include/wx-2.8/wx`;
		
		print "making the contrib....\n";
		chdir("contrib");
		`make  >&1>&2`;
		
		print "installing the contribs.... \n";
		`make install >&1>&2`;
	}		
}

print "makewx is done.\n";

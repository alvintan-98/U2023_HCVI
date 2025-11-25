#!/usr/bin/perl -w

# This script is used by the Tester Archive Daemon to send the contents of
# /etc/system if it has changed since the last send. It is run by the
# Tester Archive Daemon each time it detects that it is time to send data.
# This script is for LTX use only and is not intended to be run by hand.
#
# Revision History
# Script Revision  OS Revision Comment
#   1.0              R10.9.1   Created.

BEGIN {
    use FindBin;
    push( @INC, "$FindBin::RealBin");
}

use ArchiveGlobals;

use strict;

my $needToSend = 0;
my ($fileRoot, $realFile, $sentFile);

# This script must be invoked with the path to the tester directory
if ( $#ARGV < 0 ) {
    &printUsageAndExit;
}

&initSystem ($ARGV[0]);

$realFile     = '/etc/system';
$fileRoot     = 'etcSystem.txt';
$sentFile     = &getFilePath($fileRoot);

# If the sent file exists then we have sent it at least once
if ( -e $sentFile ) {
    # If the sent copy differs from the real file, back it up and we need to send
    if (&filesDiffer ( $realFile, $sentFile)) {
        &backupFile ($sentFile);
        &printMsg("...File has changed, need to send $realFile") if $DEBUG;
        $needToSend = 1;
    }
} else {
    &printMsg("...Never sent before, need to send $realFile") if $DEBUG;
    $needToSend = 1;
}    

# If we need to send, get a copy of the real file and then spool the file
# to be sent.
if ($needToSend) { 
    &copyFile ( $realFile, $sentFile);
    &putFileInSendingPlace ( $sentFile, $fileRoot);
} else {
    &printMsg("...Don't need to do anything") if $DEBUG;    
}


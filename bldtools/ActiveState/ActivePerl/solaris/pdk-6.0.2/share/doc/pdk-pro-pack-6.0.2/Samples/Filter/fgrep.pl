#!/opt/ActivePerl-5.8/bin/perl-static -w

# 
# This script will emulate the fgrep command.  It takes
# a single argument which is the string to search for.
# 

use strict;

usage() unless @ARGV >= 1;
my $string = shift;

while (<>) {
    next unless /$string/io;
    print;
}


sub usage {
    (my $progname = $0) =~ s/.*[\\\/]//;
    die "Usage: $progname <string> [<file>...]\n";
}

=begin Filter-Builder

This chunk encodes the Filter Builder state.  If this file is opened
with the Filter Builder, it uses this to restore the state.  You can
delete this section if you don't need to open the script in Filter
Builder again.

FB1:BQYDAAAABgQCAAAAAAAAAAdyZXBsYWNlBAMAAAAHCgEwAAAAB3JlcGxh
Y2UKATEAAAAFaW5wdXQKATEAAAAEZGVzYwoBMQAAAAN2YXIKATEAAAAGb3V0
cHV0CgExAAAABWhwYW5lCgExAAAABnNlbGVjdAAAAAR2aWV3CmpUaGlzIHNj
cmlwdCB3aWxsIGVtdWxhdGUgdGhlIGZncmVwIGNvbW1hbmQuICBJdCB0YWtl
cwphIHNpbmdsZSBhcmd1bWVudCB3aGljaCBpcyB0aGUgc3RyaW5nIHRvIHNl
YXJjaCBmb3IuAAAABGRlc2MEAgAAAAEEAwAAAAIKCnBlcmx4cy5jb20AAAAF
dmFsdWUKByRzdHJpbmcAAAAEbmFtZQAAAAl2YXJpYWJsZXMKIGZiNjllZTVl
MGZjZmI5MjNmNDI2MzliMDE3OTc5Y2YyAAAAA21kNQQCAAAAAQQDAAAADAoB
MQAAAAtpZ25vcmVfY2FzZQoHJHN0cmluZwAAAAJyZQQCAAAABAoLLWJhY2tn
cm91bmQKByNmZmNmMTkKCy1mb3JlZ3JvdW5kCgVibGFjawAAAA1tYXRjaHRh
Z19jb25mCIAAAAAJcmVfZ3JvdXBzCgcjZmZjZjE5AAAABWNvbG9yCgAAAAAG
cmVfbmVnBAIAAAABBAIAAAADCIAKATAKATcAAAAKcmVfdmFyX3JlZgoHJHN0
cmluZwAAAAR0ZXh0CgJTMQAAAAJpZAUAAAAGcmVfZXJyCgExAAAAB2VuYWJs
ZWQKCmNvbnRhaW5pbmcAAAACb3AAAAAGc2VsZWN0SJbr3wOwezofhIpAzlor
wg==

=end Filter-Builder


use strict;
use URI;
use LWP;

my $ua = LWP::UserAgent->new;
my $res = $ua->get(URI->new("http://www.ActiveState.com"));

if ($res->is_success) {
    print $res->header("Title"), "\n";
}
else {
    print $res->status_line, "\n";
}

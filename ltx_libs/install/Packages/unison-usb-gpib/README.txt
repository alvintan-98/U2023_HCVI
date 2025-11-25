http://spr.ltxc.com/?Function=ShowTask&KeyVal=178113
http://spr.ltxc.com/?Function=ShowTask&KeyVal=178113

Creates the unison-usb-gpib rpm

Example

# ./makerpm -v 4.2.0 -r 1

To update to a new version e.g. 4.2.2

ct co src
ct mkdir src/4.2.2
Create new versions of
./src/4.2.2/99-ni_adapter.rules
./src/4.2.2/setPerms
./src/4.2.2/unison-usb-gpib.service
./src/4.2.2/kernel.tgz
./src/4.2.2/user.tgz

Example - Creating for Linux 8 (after updates to makerpm):

(as build):

ct setview brinaldo_LINUX_NEXT_186442

cd /vobs/ltx_libs/install/Packages/unison-usb-gpib
./makerpm -v 4.2.0 -r 3
cp /tmp/rpmgen.$PID/RPMS/x86_64/unison-usb-gpib-4.2.0-3.el7.x86_64.rpm /u/brinaldo/linux_next


DESCRIPTION:
This faModule is used with the TSK prober.
This faModule will send the "b" command to the prober
to get back the scribe data. It will parse the scribe
data and get the waferID and lotID from the scribe data.

To build faModule:
You need to have CURI installed to build the faModule.
Make sure the makefile is a link to /opt/ateTools/curi/unison/dev/makeTemplates/makefile.curi.
gmake // this will build a Debug faModule.
gmake CFG=Release  // This will build a Relese faModule.

The curi_conf.xml shows how to add the faModule.
Search for User_Path in the curi_conf.xml file.  
Change the User_Path to point to the directory that 
the fa_userhooks.so library is in.
        <ConfigEnv Equipment_Path="/opt/ateTools/curi/unison/lib" 
	Communications_Path="/opt/ateTools/curi/unison/lib" 
	User_Path="<User Path to fa_userhooks.so directory>"/> <!--replace <...> with path to directory where fa_userhooks.so reside./-->
	User_Path="/u/jpanopul/RELEASE/CURI/SPR156456/fa_module/Release"/> <!--This is an example for where the fa_userhooks.so reside./-->

Comment out the UserLibrary section for "Diamond Production Hooks" 
   <!--UserLibrary AccessName="Diamond Production Hooks" Library="dmd_production_hooks">
        <Settings>
            <boolSetting token="Laser Allowed" value="FALSE"/>
        </Settings>
    </UserLibrary-->

Add the UserLibrary section for "Demo famodule".
     <UserLibrary AccessName="Demo famodule" Library="fa_userhooks">
	<Settings>
	     <stringSetting token="Module Type" value="FAPROC Module"/>
	     <stringSetting token="Priority" value="50"/>
	</Settings>
    </UserLibrary>
	

For the "TSK UF_Series" Equipment (or the name of the equipment you are using)
Add the following lines:
            <boolSetting token="Equipment Sets Lot ID" value="TRUE"/>
            <boolSetting token="Equipment Sets Map ID" value="TRUE"/>
            <boolSetting token="Alpha Numeric Map ID" value="TRUE"/> 

See the ""TSK UF_Series" equipment in this curi_conf.xml
for the lsit of tokens that that are set.

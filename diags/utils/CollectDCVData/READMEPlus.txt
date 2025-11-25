/vobs/diags/utils/CollectDCVData/

CollectDCVDataPlus README

usage: "/vobs/diags/utils/CollectDCVData/collectDCVDataPlus.py [-f] [calfiles] [appendstring <string>] [help]"
	** if on centos6, "python /vobs/diags/utils/CollectDCVData/collectDCVDataPlus.py"

If [-f], skip regular inputs and grab arguments from command line.

If [calfiles], calfiles modified in the last two weeks are copied over to destination directory.

If [appendstring <string>], <string> is appended to the end of the directory name.

This python script automatically creates directories for DCV data, launches SMC+, then gathers relevant data when SMC+ is closed. It stores the previous stdf files into a subdirectory of checker_dlog with the current date. It creates a new directory with the current date and build in dcv_char and transfers over the cmiLog, errorTool, dataviewer log, and stdf files when the user closes SMC+.

To use the script, set the os/target and log into the tester as usual. Once the script is started, it will ask for inputs depending on if the user put [-f] or not. Then, the previous stdf files will be archived and the directory for the our data is made in dcv_char. At this point, SMC+ will launch (with a 10 second delay) and the user will run their tasks as usual. Upon completion of the tasks, the user can exit SMC+ and the script will recognize this and copy over all relevant data into our target directory.

This script also checks the Guardband and sends an email with the results of the Guard and attch the Dataviewer file if the file size is below 9Meg.





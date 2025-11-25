*********************************************
Unison Guided Programming database generator
*********************************************

Generator application is renamed and moved (SPR146836):
From /vobs/src/4gl_tools/gp/GpDBgen/GpDBgen
To /ltx/bin/gp_db_generator
Now available without view setting. Available after setting OS.


Command line options:

1. Generate general database and links to documentation html files.
/ltx/bin/gp_db_generator ../DOC ../API/applib.gpdb

2. Generate database for GP general operation.
/ltx/bin/gp_db_generator -xml /ltx/unison/ltx/docs/UnisonAPIGP/xml /ltx/unison/ltx/docs/UnisonAPIGP/unison.gpdb

3. Add links to documentation html files to existing general database.
/ltx/bin/gp_db_generator -html /ltx/unison/ltx/docs/UnisonAPI/html /ltx/unison/ltx/docs/UnisonAPIGP/unison.gpdb

Documentation generation Doxyfile should have tag file generation enabled
GENERATE_TAGFILE = default.tags

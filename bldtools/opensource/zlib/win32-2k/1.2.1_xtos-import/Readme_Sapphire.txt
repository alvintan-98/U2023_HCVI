This is zlib 1.2.1, built by Steve Roehling in the distant past, 
and imported into /vobs/bldtools from xtos_main.

This area contains only a subset of ZLib - just that stuff we need
for Sapphire. The complete set of ZLib (including all of the sources)
lives in \\topgun-sjc\CM\Sapphire_Third_Party_Installers\ZipLibrary\ZLib1.2.1

Only a subset of ZLib sources are checked into ClearCase in order to
keep vob & snapshot view sizes from having to provide all the extra space
for all of ZLib, which is quite large. It also is faster to deploy ZLib 
components using this method compared to deploying it to all the PCs using
the 'standard image' approach.

Of those boost libraries that are available, only regex was tested or
considered fully deployed. See other README_Sapphire.txt files within
this directory tree for more specific details.  Here what was checked
in taken to support the deployment of regex:



ZipLibraray\regex
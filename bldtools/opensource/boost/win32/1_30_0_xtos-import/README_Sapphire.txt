This area contains only a subset of boost - just that stuff we need
for Sapphire. The complete set of boost (including all of the sources)
lives in 

\\boron01\sapphire00\topgun_cm\Sapphire_Third_Party_Installers\Boost\boost_1_30_0
a.k.a /home/nfs/sapphire00/topgun_cm/Sapphire_Third_Party_Installers/Boost/boost_1_30_0 

Only a subset of boost sources are checked into ClearCase in order to
keep vob & snapshot view sizes from having to provide all the extra space
for all of boost, which is quite large. It also is faster to deploy boost
components using this method compared to deploying it to all the PCs using
the 'standard image' approach.

Of those boost libraries that are available, only regex was tested or
considered fully deployed. See other README_Sapphire.txt files within
this directory tree for more specific details.  Here what was checked
in taken to support the deployment of regex:

boost\config
boost\detail
boost\mpl
boost\preprocessor
boost\regex
boost\type_traits
boost\*.hpp


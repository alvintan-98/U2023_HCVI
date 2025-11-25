//
// Copyright (C) LTX Corporation 2014
//               ALL RIGHTS RESERVED
//
// Author: Sean Hunter
// Module: PugiXmlTest.cpp
// Created: Mar 28, 2014
//
// Description:
//

#include <unit_test/LtxSutMacros.h>
#include <string>
#include <pugixml.hpp>
#include <stdexcept>

using namespace pugi;

TEST(BasicTest)
{
    std::string path = "PugiXmlTest.xml";

    xml_document doc;
    xml_parse_result result = doc.load_file(path.c_str());

    if (result)
    {
        xml_node release_association = doc.child("ReleaseAssociation");
        xml_node ver = release_association.child("QualifiedRelease").child("Version");
        if (!ver)
        {
            throw std::runtime_error("Version not found");
        }

        CHECK_EQUAL(std::string("U1.2.3"), ver.child_value());

        size_t counts[] = {0,0};
        std::string names[] = {"NIGHTHAWK","BirdName","BirdName2"};
        std::string revs[] = {"Rev1","Rev2","Rev3"};
        std::string paths[] = {"/opt/something/NIGHTHAWK/U1.2.3/Rev1",
        						"/opt/something/BirdName/U1.2.3/Rev2",
        						"/opt/something/BirdName2/U1.2.3/Rev3"};

        for (xml_node addons = release_association.child("Addons"); addons; addons = addons.next_sibling("Addons"))
        {   
	        for (xml_node addon = addons.child("Addon"); addon; addon = addon.next_sibling("Addon"))
	        {
        		CHECK_EQUAL(names[counts[1]], addon.child("Name").child_value());
        		CHECK_EQUAL(revs[counts[1]], addon.child("Revision").child_value());
        		CHECK_EQUAL(paths[counts[1]], addon.child("Path").child_value());
        		counts[1]++;
	        }
        	counts[0]++;
    	}

    	CHECK_EQUAL(2, counts[0]);
    	CHECK_EQUAL(3, counts[1]);

    }
    else
    {
        std::cerr << "Could not load file " << path << std::endl;
    }
}

SIMPLE_RUN_ALL()

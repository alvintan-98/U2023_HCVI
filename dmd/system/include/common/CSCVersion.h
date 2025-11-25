
#ifndef CSC_VERSION_H
#define CSC_VERSION_H

#include <iostream>

class Version {

public:
    //need defaut constructor
    Version ();
    ~Version ();
    //virtual ~Version()=0;

    //void ShowProductInfo ();
    //void ShowMarketingVersion ();
    //void ShowBaseline ();
    //void ShowComponentInfo ();
    //void ShowProductComponentInfo ();

	std::string getMarketingVersion() const { return m_strMarketingVersion; }

protected:
    void SetBaseline (std::string);
    void SetCompName (std::string);

private:
    std::string m_strMarketingVersion;
    std::string m_strBaseline;
    std::string m_strCcaseVersion;
    std::string m_strCompName;
};

#endif

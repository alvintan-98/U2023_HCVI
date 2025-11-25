#ifndef FXBACKPLANESHADOW_H
#define FXBACKPLANESHADOW_H

struct FX1BackplaneCxtData {
    int stub;
};

struct FX1BackplaneIndData {
    int stub;
};

class FX1BackplaneShadow {
public:
    FX1BackplaneShadow(FX1BackplaneCxtData* cxtData, FX1BackplaneIndData* indData) :
        m_cxtData(cxtData), m_indData(indData) {}

    void Init() {}
private:
    FX1BackplaneCxtData* m_cxtData;
    FX1BackplaneIndData* m_indData;
};


#endif //FXBACKPLANESHADOW_H

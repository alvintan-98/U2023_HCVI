#ifndef CSC_SPEC_EQU_DATA_
#define CSC_SPEC_EQU_DATA_

#include <string>

// this is the common data class. It will be used in timing/dc/pin pmu..
// structure. Expression, value and update flag are together.
class CSCSpecEquData 
{
public:
    CSCSpecEquData() {m_update = false; m_expr.clear(); m_value.clear(); m_stilOrder = -1;}
    CSCSpecEquData(const std::string &expr, const double value, bool update, int stilOrder) {
       m_expr = expr;
       m_value[0] = value;
       // the update flag. true - value has been changed.
       m_update = update;
       m_stilOrder = stilOrder;
    }
  //copy constructor to allow copying of the object easier
  CSCSpecEquData(const CSCSpecEquData& theOther){
    m_expr = theOther.m_expr;
    m_value = theOther.m_value;
    m_update = theOther.m_update;
    m_stilOrder = theOther.m_stilOrder;
  }
    std::string getExpr() const { return m_expr; }
    void setExpr(const std::string &expr) { m_expr = expr; }
    //double getValue()  { return m_value[0]; }
     std::map<unsigned long, double> getValue()const { return m_value; }
    void setValue(const double value, unsigned long site) { m_value[site] = value; }
    double getValue(unsigned long site)  { return m_value[site]; }
    bool getUpdate() const { return m_update; }
    void setUpdate(const bool update) { m_update = update; }
    void setStilOrder(int order) { m_stilOrder  = order; }
    int  getStilOrder() const { return m_stilOrder; }
    bool operator==(const CSCSpecEquData &inData) {
       return ((m_expr == inData.getExpr()) && 
               (m_value == inData.getValue()) &&
               (m_update == inData.getUpdate()) &&
               (m_stilOrder == inData.getStilOrder()));
    }
    CSCSpecEquData &operator=(const CSCSpecEquData &source) {
        if ( this != &source) {
           m_expr = source.m_expr;
           m_value = source.m_value;
           m_update = source.m_update;
           m_stilOrder = source.m_stilOrder;
        }
        return *this;
    }
private:
    // the expression.
    std::string m_expr;
    // the current value.
    std::map<unsigned long, double> m_value;
    // the update flag. true/false. 
    // it will tell if need to update hardware.
    bool m_update;
    int m_stilOrder;
};

#endif

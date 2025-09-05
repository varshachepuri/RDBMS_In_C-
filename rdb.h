#include <iostream>
#include <list>
#include <string>
#include <tuple>
#include <vector>
//#include "rdb-attr.cpp"

using namespace std;




class Attr;
class Record;
class Relation;

/*
class Attr{//Base class for attributes
    //Add operators for different attribute type in derived classes
    public: virtual bool operator== (const Attr& right) = 0;
    virtual bool operator!= (const Attr& right) = 0;
    virtual bool operator< (const Attr& right) = 0;
    virtual bool operator<= (const Attr& right) = 0;
    virtual bool operator> (const Attr& right) = 0;
    virtual bool operator>= (const Attr& right) = 0;
    class integerAttribute;
    class floatAttribute;
    class stringAttribute;

};



class Record{//storing data for each record
    vector <Attr*> attrptr;
    //methods
    public:
    void addAttr(Attr* attr){
        attrptr.push_back(attr);
    }
    vector <Attr*> getAttrs() const {
        return attrptr;
    }
};

class Relation{//storing a relation
    int nattr, nrecs; //number of attributes and records
    vector <string> attrnames; //schema
    vector <int> attrinds; //mapping schema to indices
    list <Record*> recs; //list of records
    //methods
    public:
    Relation(int nattrs, vector <string> attrnames_): nattr(nattrs), attrnames(attrnames_){
        nrecs = 0;
        for(int i=0; i<nattr; i++){
            attrinds[i] = i;
        }
    }
    ~Relation(){}
    void add_record(Record* record) {
        recs.push_back(record);
        nrecs++;
    }

    list<Record*> get_records() const {
        return recs;
    }
    void print() const {
        cout<< "Relation: "<<endl;
        for (const string& name : attrnames) {
            cout << name << "   ";
        }
        cout << endl;
        for(Record* record : recs){
            vector <Attr*> attrs = record->getAttrs();
            for(Attr* attre : attrs){
                if(dynamic_cast<integerAttribute*>(attre)){
                    cout << static_cast<integerAttribute*>(attre)->getValue() << "  ";
                }
                else if(dynamic_cast<floatAttribute*>(attre)) {
                    cout << static_cast<floatAttribute*>(attre)->getValue() << "  ";
                }
                else if(dynamic_cast<stringAttribute*>(attre)){
                    cout << static_cast<stringAttribute*>(attre)->getValue() << "  ";
                }
            }
            cout<<endl;
        }
    }
};
*/







//

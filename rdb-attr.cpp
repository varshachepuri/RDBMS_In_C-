#include <iostream>
#include "rdb.h"

using namespace std;

struct DNFformula{
    list<list<tuple<string, char, Attr*>>> ops;
};
typedef struct DNFformula DNFformula;


class Attr{//Base class for attributes
    //Add operators for different attribute type in derived classes
    public: virtual bool operator== (const Attr& right) = 0;
    virtual bool operator!= (const Attr& right) = 0;
    virtual bool operator< (const Attr& right) = 0;
    virtual bool operator<= (const Attr& right) = 0;
    virtual bool operator> (const Attr& right) = 0;
    virtual bool operator>= (const Attr& right) = 0;
    // class integerAttribute;
    // class floatAttribute;
    // class stringAttribute;

};

class integerAttribute : public Attr{//Integer Attribute
    int value;
    public:
    integerAttribute(int val_) : value(val_) {}
    virtual ~integerAttribute() {}
    int getValue(){
        return value;
    }

    bool operator== (const Attr& right) override {//operator == for intattr
        const integerAttribute* intattr = dynamic_cast<const integerAttribute*>(&right);
        if(intattr == nullptr){
            return false;
        }
        return value == intattr->value;
    }
    bool operator!= (const Attr& right) override {//operator != for intattr
        const integerAttribute* intattr = dynamic_cast<const integerAttribute*>(&right);
        if(intattr == nullptr){
            return true;
        }
        return (value != intattr->value);
    }
    bool operator< (const Attr& right) override {//operator < for intattr
        const integerAttribute* intattr = dynamic_cast<const integerAttribute*>(&right);
        if(intattr == nullptr){
            return false;
        }
        // return (value < intattr->value);
        if(value<intattr->value){
            return true;
        }
        else return false;
    }
    bool operator<= (const Attr& right) override {//operator <= for intattr
        const integerAttribute* intattr = dynamic_cast<const integerAttribute*>(&right);
        if(intattr == nullptr){
            return false;
        }
        if(value<=intattr->value){
            return true;
        }
        else return false;
    }
    bool operator> (const Attr& right) override {//operator > for intattr
        const integerAttribute* intattr = dynamic_cast<const integerAttribute*>(&right);
        if(intattr == nullptr){
            return false;
        }
        return (value > intattr->value);
    }
    bool operator>= (const Attr& right) override {//operator >= for intattr
        const integerAttribute* intattr = dynamic_cast<const integerAttribute*>(&right);
        if(intattr == nullptr){
            return false;
        }
        return (value >= intattr->value);
    }
};

class floatAttribute : public Attr{ //Float Attribute
    float value;
    public:
    floatAttribute(float val_) : value(val_) {}
    virtual ~floatAttribute() {}
    float getValue(){
        return value;
    }

    bool operator== (const Attr& right) override {//operator == for floatattr
        const floatAttribute* floattr = dynamic_cast<const floatAttribute*>(&right);
        if(floattr == nullptr){
            return false;
        }
        return (value == floattr->value);
    }
    bool operator!= (const Attr& right) override {//operator != for floatattr
        const floatAttribute* floattr = dynamic_cast<const floatAttribute*>(&right);
        if(floattr == nullptr){
            return true;
        }
        return (value != floattr->value);
    }
    bool operator< (const Attr& right) override {//operator < for floatattr
        const floatAttribute* floattr = dynamic_cast<const floatAttribute*>(&right);
        if(floattr == nullptr){
            return false;
        }
        return (value < floattr->value);
    }
    bool operator<= (const Attr& right) override {//operator <= for floatattr
        const floatAttribute* floattr = dynamic_cast<const floatAttribute*>(&right);
        if(floattr == nullptr){
            return false;
        }
        return (value <= floattr->value);
    }
    bool operator> (const Attr& right) override {//operator > for floatattr
        const floatAttribute* floattr = dynamic_cast<const floatAttribute*>(&right);
        if(floattr == nullptr){
            return false;
        }
        return (value > floattr->value);
    }
    bool operator>= (const Attr& right) override {//operator >= for floatattr
        const floatAttribute* floattr = dynamic_cast<const floatAttribute*>(&right);
        if(floattr == nullptr){
            return false;
        }
        return (value >= floattr->value);
    }
};

class stringAttribute : public Attr{ //String Attribute
    string value;
    public:
    stringAttribute(string val_) : value(val_) {}
    virtual ~stringAttribute() {}
    string getValue(){
        return value;
    }

    bool operator== (const Attr& right) override {//operator == for stringattr
        const stringAttribute* strattr = dynamic_cast<const stringAttribute*>(&right);
        if(strattr == nullptr){
            return false;
        }
        return (value == strattr->value);
    }
    bool operator!= (const Attr& right) override {//operator != for stringattr
        const stringAttribute* strattr = dynamic_cast<const stringAttribute*>(&right);
        if(strattr == nullptr){
            return true;
        }
        return (value != strattr->value);
    }
    bool operator< (const Attr& right) override {//operator < for stringattr
        const stringAttribute* strattr = dynamic_cast<const stringAttribute*>(&right);
        if(strattr == nullptr){
            return false;
        }
        return (value < strattr->value);
    }
    bool operator<= (const Attr& right) override {//operator <= for stringattr
        const stringAttribute* strattr = dynamic_cast<const stringAttribute*>(&right);
        if(strattr == nullptr){
            return false;
        }
        return (value <= strattr->value);
    }
    bool operator> (const Attr& right) override {//operator > for stringattr
        const stringAttribute* strattr = dynamic_cast<const stringAttribute*>(&right);
        if(strattr == nullptr){
            return false;
        }
        return (value > strattr->value);
    }
    bool operator>= (const Attr& right) override {//operator >= for stringattr
        const stringAttribute* strattr = dynamic_cast<const stringAttribute*>(&right);
        if(strattr == nullptr){
            return false;
        }
        return (value >= strattr->value);
    }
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
        for(int i=0; i<nattrs; i++){
            attrinds.push_back(i);
        }

    }
    void add_record(Record* record) {
        recs.push_back(record);
        nrecs++;
    }

    //get methods
    vector <string> get_attrnames() const {
        return attrnames;
    }
    int get_attrinds() const {
        return attrinds.size();
    }
    int get_nrecs() const {
        return nrecs;
    }
    list<Record*> get_records() const {
        return recs;
    }

    //set method
    void set_attrnames(int idx, string s){
        attrnames[idx] = s;
    }

    //projection
    Relation*project(list<string> projectattrs){
        if(this==NULL){
            return NULL;
        }
        vector <string> attr_names;
        vector <int> atrindices;
        for(int i=0; i<attrinds.size(); i++){
            for(string attree : projectattrs){
                if(attrnames[i] == attree){
                    atrindices.push_back(i);
                    attr_names.push_back(attree);
                }
            }
        }
        Relation*R2 = new Relation(attr_names.size(), attr_names);
        for(Record* record : recs){
            Record* rec = new Record();
            for(int i=0; i<record->getAttrs().size(); i++){
                for(int j : atrindices){
                    if(j == i){
                        rec->addAttr(record->getAttrs()[i]);
                    }
                }
            }
            R2->add_record(rec);
        }
        return R2;
    }

    //get atrributes with attribute name
    Attr* get_atreswithname(Record* r, string atrname){
        for(int i=0; i<attrinds.size(); i++){
                if(attrnames[i] == atrname){
                    return r->getAttrs()[i];
                }
        }
        return NULL;
    }

    //searching a record with particular attribute
    Record*searchrecord(string attrname, Attr* attr){
        for(Record* rec : recs){
            if(this->get_atreswithname(rec, attrname)->operator==(*attr)){
                return rec;
            }
        }
        return NULL;
    }

    //selection
    Relation*select(DNFformula* f){
        Relation* R = new Relation(attrinds.size(), attrnames);
        for(Record* rec : recs){
            bool result=false;
            for(auto conjunction : f->ops){
                for(auto tup : conjunction){
                    string attrName = get<0>(tup);
                    char op = get<1>(tup);
                    Attr* constant = get<2>(tup);
                    if(op == '='){
                        if(R->get_atreswithname(rec, attrName)->operator==(*constant)){
                            result = true;
                        }
                        else {
                            result = false;
                            break;
                        }
                    }
                    else if(op == '!'){
                        if(R->get_atreswithname(rec, attrName)->operator!=(*constant)){
                            result = true;
                        }
                        else {
                            result = false;
                            break;
                        }
                    }
                    else if(op == '<'){
                        if(R->get_atreswithname(rec, attrName)->operator<(*constant)){
                            result = true;
                        }
                        else {
                            result = false;
                            break;
                        }
                    }
                    else if(op == '('){
                        if(R->get_atreswithname(rec, attrName)->operator<=(*constant)){
                            result = true;
                        }
                        else {
                            result = false;
                            break;
                        }
                    }
                    else if(op == '>'){
                        if(R->get_atreswithname(rec, attrName)->operator>(*constant)){
                            result = true;
                        }
                        else {
                            result = false;
                            break;
                        }
                    }
                    else if(op == ')'){
                        if(R->get_atreswithname(rec, attrName)->operator>=(*constant)){
                            result = true;
                        }
                        else {
                            result = false;
                            break;
                        }
                    }
                    else {
                        result = false;
                        break;
                    }
                }
                if(result==true){
                    break;
                }
            }
            if(result == true){
                R->add_record(rec);
            }
        }
        return R;
    }

    list<Record*> selectrec(list<tuple<string, char, Attr*>> L){
        list<Record*> resul;
        for(Record* rec : recs){
            bool result=false;
                for(auto tup : L){
                    string attrName = get<0>(tup);
                    char op = get<1>(tup);
                    Attr* constant = get<2>(tup);
                    if(this->get_atreswithname(rec, attrName)->operator==(*constant)){
                        result = true;
                    }
                    else {
                        result = false;
                        break;
                    }
                }
                if(result==true){
                    resul.push_back(rec);
                }
        }
        return resul;
    }

    void print() const {  //printing a relation
        int i=100;
        cout<< "Relation: "<<endl;
        for (const string& name : attrnames) {
            cout << name << "    ||   ";
        }
        cout << endl;
        for(Record* record : recs){
            vector <Attr*> attrs = record->getAttrs();
            for(Attr* attre : attrs){
                if(dynamic_cast<integerAttribute*>(attre)){
                    cout << static_cast<integerAttribute*>(attre)->getValue() << "  ";
                }
                else if(dynamic_cast<floatAttribute*>(attre)) {
                    cout << static_cast<floatAttribute*>(attre)->getValue() << " ";
                }
                else if(dynamic_cast<stringAttribute*>(attre)){
                    cout << static_cast<stringAttribute*>(attre)->getValue() << " ";
                }
                cout<<"--   ";
            }
            cout<<endl;
            cout<<endl;
        }
        i = 100;
        while(i--) cout<<"=";
        cout<<endl;
    }
};



// int main(){
//     Relation* R1 = new Relation(2, {"student", "marks"});
//     Record*r1 = new Record();
//     r1->addAttr(new stringAttribute("pavan"));
//     r1->addAttr(new integerAttribute(100));
//     R1->add_record(r1);

//     Record*r2 = new Record();
//     r2->addAttr(new stringAttribute("simma"));
//     r2->addAttr(new floatAttribute(99.999));
//     R1->add_record(r2);

//     R1->print();

//     delete R1;
//     // delete r1;
//     // delete r2;
//     return 0;
// }









//

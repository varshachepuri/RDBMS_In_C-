#include <iostream>
#include "rdb.h"
#include "rdb-attr.cpp"


using namespace std;

Relation* Union(Relation* R1, Relation* R2); //Union
Relation* difference(Relation* R1, Relation* R2); //Difference
Relation* cartesianproduct(Relation* R1, Relation* R2); //Cartesian product
Relation* projection(Relation* R1, list<string> projectattrs); //projection
Relation* Union(Relation* R1, DNFformula* f);
Relation* difference(Relation*R, string s1, string s2);  //difference

Relation* Union(Relation* R1, Relation* R2){  //Union Records of both R1 and R2
    
    if(R1->get_attrnames() != R2->get_attrnames()){
        return NULL;
    }
    else {
        Relation* R3 = new Relation(R1->get_attrinds(), R1->get_attrnames());
        for(Record* record : R1->get_records()){
            bool match = false;
            for (Record * r_ : R2->get_records()) {
                bool equal = true;
                for (int i = 0; i < R2->get_attrinds(); i++) {
                    if (!(*(record->getAttrs()[i]) == *(r_->getAttrs()[i]))){
                        equal = false;
                        break;
                    }
                }
                if (equal) {
                    match = true;
                    break;
                }
            }
            if (!match) {
                R3->add_record(record);
            }
        }
        for (Record*rec : R2->get_records()){
            R3->add_record(rec);
        }
        return R3;
    }
}
Relation* difference(Relation* R1, Relation* R2){   //Difference Records in R1 but not in R2
    if(R1->get_attrnames() != R2->get_attrnames()){
        return NULL;
    }
    else {
        Relation* R3 = new Relation(R1->get_attrinds(), R1->get_attrnames());
        for(Record* record : R1->get_records()){
            bool match = false;
            for (Record * r_ : R2->get_records()) {
                bool equal = true;
                for (int i = 0; i < R2->get_attrinds(); i++) {
                    if (!(*(record->getAttrs()[i]) == *(r_->getAttrs()[i]))){
                        equal = false;
                        break;
                    }
                }
                if (equal) {
                    match = true;
                    break;
                }
            }
            if (!match) {
                R3->add_record(record);
            }
        }
        return R3;
    }
}
Relation*cartesianproduct(Relation*R1, Relation*R2){  //Cartesian product All possible pairs of records from R1 and R2
    if(R1==NULL && R2==NULL){
        return NULL;
    }
    vector <string> attr_names;
    for(int i=0; i<R1->get_attrinds(); i++){
        attr_names.push_back(R1->get_attrnames()[i]);
    }
    for(int i=0; i<R2->get_attrinds(); i++){
        attr_names.push_back(R2->get_attrnames()[i]);
    }
    Relation*R3 = new Relation(R1->get_attrinds()+R2->get_attrinds(), attr_names);
    for(Record* record : R1->get_records()){
        for(Record* r_ : R2->get_records()){
            Record*r3 = new Record();
            for(Attr* attre : record->getAttrs()){
                r3->addAttr(attre);
            }
            for(Attr* atr : r_->getAttrs()){
                r3->addAttr(atr);
            }
            R3->add_record(r3);
        }
    }
    return R3;
}
Relation*projection(Relation* R1, list<string> projectattrs){  //Projection New relation with a subset of columns
    return R1->project(projectattrs);
}
Relation* Union(Relation* R1, DNFformula* f){   //Selection New relation with a subset of records
    return R1->select(f);
}

Relation*difference(Relation*R, string s1, string s2){   //Rename an attribute in schema
    for(int i=0; i<R->get_attrinds(); i++){
        if(R->get_attrnames()[i] == s1){
            R->set_attrnames(i, s2);
        }
    }
    return R;
}





// int main(){
    
//     Relation* R2 = new Relation(2, {"student", "marks"});
//     Record*r3 = new Record();
//     r3->addAttr(new stringAttribute("pavan"));
//     r3->addAttr(new integerAttribute(100));
//     R2->add_record(r3);

//     Record*r4 = new Record();
//     r4->addAttr(new stringAttribute("kumar"));
//     r4->addAttr(new integerAttribute(98));
//     R2->add_record(r4);
    
//     Record*r7 = new Record();
//     r7->addAttr(new stringAttribute("simma"));
//     r7->addAttr(new integerAttribute(94));
//     R2->add_record(r7);
//     R2->print();
    
//     DNFformula F;
//     tuple<string, char, Attr*> t = tuple<string, char, Attr*> ("marks", '<', new integerAttribute(100));
//     //tuple<string, char, Attr*> v = tuple<string, char, Attr*> ("student", '=', new stringAttribute("simma"));
//     list<tuple<string, char, Attr*>> l;
//     l.push_back(t);
//     //l.push_back(v);
//     F.ops.push_back(l);
//     Relation* R8 = Union(R2, &F);
//     R8->print();
    
    

//     delete R2;
//     return 0;
// }






/*

Relation* R1 = new Relation(2, {"student", "marks"});
    Record*r1 = new Record();
    r1->addAttr(new stringAttribute("pavan"));
    r1->addAttr(new integerAttribute(100));
    R1->add_record(r1);

    Record*r2 = new Record();
    r2->addAttr(new stringAttribute("simma"));
    r2->addAttr(new floatAttribute(99.999));
    R1->add_record(r2);
    // R1->print();

    // Relation*R3 = Union(R1, R2);
    // R3->print();

    // Relation*R4 = difference(R1, R2);
    // R4->print();

        // R1 = difference(R1, "marks", "result");
    // R1->print();

    Relation* R5 = new Relation(2, {"colour", "avg"});
    Record*r5 = new Record();
    r5->addAttr(new stringAttribute("red"));
    r5->addAttr(new integerAttribute(10));
    R5->add_record(r5);

    Record*r6 = new Record();
    r6->addAttr(new stringAttribute("green"));
    r6->addAttr(new integerAttribute(9));
    R5->add_record(r6);
    R5->print();

    Relation* R6 = cartesianproduct(R2, R5);
    R6->print();



    Relation* R7 = projection(R6, {"colour", "marks", "avg"});
    R7->print();


    delete R5;
    delete R6;
   

    //delete R1;
    // delete R3;
    // delete R4;
     delete R7;


*/

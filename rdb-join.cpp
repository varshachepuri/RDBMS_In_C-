#include <iostream>
#include "rdb.h"
//#include "rdb-attr.cpp"
#include "rdb-basics.cpp"

using namespace std;

Relation* naturaljoin(Relation* R1, Relation* R2, list<string> joinattr);  //Natural join


Relation*naturaljoin(Relation* R1, Relation* R2, list<string> joinattr){

    int H[10] = {0};
    for(int i=0; i<R1->get_attrinds(); i++){
        for(string str : joinattr){
            if(R1->get_attrnames()[i]==str){
                H[i] = 1;
                break;
            }
            else {
                H[i] = 0;
            }
        }
    }
    vector <string> attrrnames;
    /*for(string str : R1->get_attrnames()){
        for(string s : joinattr){
            if(str!=s){
                attrrnames.push_back(str);
            }
        }
    }*/
    for(int i=0; i<R1->get_attrinds(); i++){
        if(H[i]==0) attrrnames.push_back(R1->get_attrnames()[i]);
    }
    for(string str : R2->get_attrnames()){
        attrrnames.push_back(str);
    }
    Relation*R = new Relation(attrrnames.size(), attrrnames);
    for(Record* rec : R1->get_records()){

        list<tuple<string, char, Attr*>> L;
        for(int i=0; i<R1->get_attrinds(); i++){
            if(H[i]==1){
                string s = R1->get_attrnames()[i];
                Attr* atr = rec->getAttrs()[i];
                L.push_back(tuple<string, char, Attr*>(s, '=', atr));

            }
        }
        for(Record* record : R2->selectrec(L)){

            Record*temp = new Record();
            for(int i=0; i<R1->get_attrinds(); i++){
                if(H[i]!=1){
                    temp->addAttr(rec->getAttrs()[i]);
                }
            }
            /*for(Attr* ater : record){
                temp->addAttr(ater);
            }*/
            for(int g=0; g<record->getAttrs().size(); g++){
                temp->addAttr(record->getAttrs()[g]);
            }
            if(temp->getAttrs().size()==attrrnames.size()){
                R->add_record(temp);
            }
        }


    }
    return R;
}



/*
int main(){
    Relation* X1 = new Relation(4, {"A", "B", "C", "D"});
    Record*rr1 = new Record();
    rr1->addAttr(new stringAttribute("alpha"));
    rr1->addAttr(new integerAttribute(1));
    rr1->addAttr(new stringAttribute("alpha"));
    rr1->addAttr(new stringAttribute("a"));
    X1->add_record(rr1);

    Record*rr2 = new Record();
    rr2->addAttr(new stringAttribute("beta"));
    rr2->addAttr(new integerAttribute(2));
    rr2->addAttr(new stringAttribute("gamma"));
    rr2->addAttr(new stringAttribute("a"));
    X1->add_record(rr2);

    Record*rr3 = new Record();
    rr3->addAttr(new stringAttribute("gamma"));
    rr3->addAttr(new integerAttribute(4));
    rr3->addAttr(new stringAttribute("beta"));
    rr3->addAttr(new stringAttribute("b"));
    X1->add_record(rr3);

    Record*rr4 = new Record();
    rr4->addAttr(new stringAttribute("alpha"));
    rr4->addAttr(new integerAttribute(1));
    rr4->addAttr(new stringAttribute("gamma"));
    rr4->addAttr(new stringAttribute("a"));
    X1->add_record(rr4);

    Record*rr5 = new Record();
    rr5->addAttr(new stringAttribute("delta"));
    rr5->addAttr(new integerAttribute(2));
    rr5->addAttr(new stringAttribute("beta"));
    rr5->addAttr(new stringAttribute("b"));
    X1->add_record(rr5);

    Relation*T = new Relation(3, {"B", "D", "E"});
    Record*tt1 = new Record();
    tt1->addAttr(new integerAttribute(1));
    tt1->addAttr(new stringAttribute("a"));
    tt1->addAttr(new stringAttribute("alpha"));
    T->add_record(tt1);

    Record*tt2 = new Record();
    tt2->addAttr(new integerAttribute(3));
    tt2->addAttr(new stringAttribute("a"));
    tt2->addAttr(new stringAttribute("beta"));
    T->add_record(tt2);

    Record*tt3 = new Record();
    tt3->addAttr(new integerAttribute(1));
    tt3->addAttr(new stringAttribute("a"));
    tt3->addAttr(new stringAttribute("gamma"));
    T->add_record(tt3);

    Record*tt4 = new Record();
    tt4->addAttr(new integerAttribute(2));
    tt4->addAttr(new stringAttribute("b"));
    tt4->addAttr(new stringAttribute("delta"));
    T->add_record(tt4);

    Record*tt5 = new Record();
    tt5->addAttr(new integerAttribute(3));
    tt5->addAttr(new stringAttribute("b"));
    tt5->addAttr(new stringAttribute("epsilon"));
    T->add_record(tt5);

    X1->print();
    T->print();

    Relation* R = nj(X1, T, {"B", "D"});
    R->print();

    delete X1;
    delete T;
    delete R;
    return 0;
}

/*

int main(){
    Relation*E = new Relation(3, {"name", "id", "dep"});
    Record* r1 = new Record();
    r1->addAttr(new stringAttribute("harry"));
    r1->addAttr(new integerAttribute(3415));
    r1->addAttr(new stringAttribute("finance"));
    E->add_record(r1);

    Record* r2 = new Record();
    r2->addAttr(new stringAttribute("sally"));
    r2->addAttr(new integerAttribute(2241));
    r2->addAttr(new stringAttribute("sales"));
    E->add_record(r2);

    Record* r3 = new Record();
    r3->addAttr(new stringAttribute("george"));
    r3->addAttr(new integerAttribute(3401));
    r3->addAttr(new stringAttribute("finance"));
    E->add_record(r3);

    Record* r4 = new Record();
    r4->addAttr(new stringAttribute("harriet"));
    r4->addAttr(new integerAttribute(2202));
    r4->addAttr(new stringAttribute("sales"));
    E->add_record(r4);

    E->print();

    Relation*D = new Relation(2, {"dep", "man"});
    Record* d1 = new Record();
    d1->addAttr(new stringAttribute("finance"));
    d1->addAttr(new stringAttribute("george"));
    D->add_record(d1);

    Record* d2 = new Record();
    d2->addAttr(new stringAttribute("sales"));
    d2->addAttr(new stringAttribute("harriet"));
    D->add_record(d2);

    Record* d3 = new Record();
    d3->addAttr(new stringAttribute("production"));
    d3->addAttr(new stringAttribute("charles"));
    D->add_record(d3);

    D->print();

    Relation* R = naturaljoin(E, D, {"dep"});
    R->print();

    delete E;
    delete D;
    delete R;
    return 0;
}
*/


/*
vector <string> commonattr;
    for(string str : joinattr){
        commonattr.push_back(str);
    }

    int H[R1->get_attrinds()];
    for(string str : joinattr){
        int i, j;
        for(int k=0; k<R1->get_attrinds(); k++){
            if(R1->get_attrnames()[k] == str){
                i = k;
            }
        }
        for(int k=0; k<R2->get_attrinds(); k++){
            if(R2->get_attrnames()[k] == str){
                j = k;
            }
        }
        H[j] = i;
    }



*/


/*

Relation* naturaljoin(Relation* R1, Relation* R2, list<string> joinattr){   //Natural join with attributes from joinattrs
    int H[10] = {0};
    for(int i=0; i<R1->get_attrinds(); i++){
        for(string str : joinattr){
            if(R1->get_attrnames()[i]==str){
                H[i] = 1;
                break;
            }
            else {
                H[i] = 0;
            }
        }
    }
    vector <string> attrrnames;
    for(string str : R1->get_attrnames()){
        for(string s : joinattr){
            if(str!=s){
                attrrnames.push_back(str);
            }
        }
    }
    for(string str : R2->get_attrnames()){
        attrrnames.push_back(str);
    }
    Relation*R = new Relation(attrrnames.size(), attrrnames);
    for(Record* rec : R1->get_records()){
        Record*temp = new Record();
        for(int i=0; i<R1->get_attrinds(); i++){
            if(H[i]!=1){
                temp->addAttr(rec->getAttrs()[i]);
            }
        }
        for(int i=0; i<R1->get_attrinds(); i++){
            if(H[i]==1){
                for(Attr* ater : R2->searchrecord(R1->get_attrnames()[i], rec->getAttrs()[i])->getAttrs()){
                    temp->addAttr(ater);
                }
            }
        }
        if(temp!=NULL && temp->getAttrs().size()==attrrnames.size()) R->add_record(temp);
    }
    return R;
}
*/

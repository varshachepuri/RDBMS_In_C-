#include <iostream>
#include "rdb.h"
//#include "rdb-attr.cpp"
//#include "rdb-basics.cpp"
#include "rdb-join.cpp"

using namespace std;

class Data{
    list <Relation*> database;
    public:
    //data (){}
    void insert(Relation* R){
        database.push_back(R);
    }
    void remove(Relation* R){
        if(R == NULL) return;
        for(Relation* rel : database){
            if(rel == R){
                database.remove(rel);
                //delete rel;
                return;
            }
        }
        return;
    }
    Relation* search(int n){
        int i = 1;
        for(Relation* rel : database){
            if(i == n){
                return rel;
            }
            i++;
        }
        return NULL;
    }
    void printall(){
        int i = 1;
        for(Relation* rel : database){
            cout<<"==>  Relation "<<i<<" : "<<endl;
            rel->print();
            i++;
        }
        return;
    }
};




int main(){
    Data* W = new Data();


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

    W->insert(E);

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

    W->insert(D);

    Relation* R1 = new Relation(2, {"student", "marks"});
    Record*t1 = new Record();
    t1->addAttr(new stringAttribute("Alice"));
    t1->addAttr(new integerAttribute(100));
    R1->add_record(t1);

    Record*t2 = new Record();
    t2->addAttr(new stringAttribute("Bob"));
    t2->addAttr(new floatAttribute(95.999));
    R1->add_record(t2);

    W->insert(R1);

    Relation* R5 = new Relation(2, {"colour", "code"});
    Record*r5 = new Record();
    r5->addAttr(new stringAttribute("red"));
    r5->addAttr(new integerAttribute(10));
    R5->add_record(r5);

    Record*r6 = new Record();
    r6->addAttr(new stringAttribute("green"));
    r6->addAttr(new integerAttribute(9));
    R5->add_record(r6);

    W->insert(R5);

    Relation* R2 = new Relation(2, {"student", "marks"});
    Record*t3 = new Record();
    t3->addAttr(new stringAttribute("Alice"));
    t3->addAttr(new integerAttribute(100));
    R2->add_record(t3);

    Record*t4 = new Record();
    t4->addAttr(new stringAttribute("Jack"));
    t4->addAttr(new integerAttribute(98));
    R2->add_record(t4);

    Record*t7 = new Record();
    t7->addAttr(new stringAttribute("Rose"));
    t7->addAttr(new integerAttribute(94));
    R2->add_record(t7);

    W->insert(R2);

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

    W->insert(X1);
    W->insert(T);


    ///menu
    int option;
    while(1){
        cout<<"MENU: "<<endl;
        cout<<"0. Print all the tables stored."<<endl;
        cout<<"1. Create a new empty table: the user can interactively enter the schema."<<endl;
        cout<<"2. Delete an existing table with all data in it."<<endl;
        cout<<"3. Add a record to a table."<<endl;
        cout<<"4. Print a table in appropriate format."<<endl;
        cout<<"5. Create a table from existing tables using the above developed operations."<<endl;
        cout<<"6. Exit"<<endl;
        cout<<endl;
        cout<< "-----Select an option from above menu-----"<<endl;
        cin>>option;
        switch(option){
            case 0: {
                cout<<"All the tables stroed in the application are : "<<endl;
                W->printall();
            }
            break;
            case 1: {
                int n;
                vector <string> atrenmes;
                cout<<"Enter the no. of Attribues : ";
                cin>>n;
                if(n<=0) break;
                for(int i=0; i<n; i++){
                    cout<<"Enter the "<<i+1<<" attribute name : ";
                    string s;
                    cin>>s;
                    atrenmes.push_back(s);
                }
                Relation* R = new Relation(n, atrenmes);
                W->insert(R);
                cout<<"An empty relation is created. You can add records to it using option 3 in menu."<<endl;
            }
            break;
            case 2: {
                W->printall();
                cout<<"Select the table you want to DELETE : ";
                int i;
                cin>>i;
                W->remove(W->search(i));
            }
            break;
            case 3: {
                W->printall();
                cout<<"Select the table in which you want to add record : ";
                int i;
                cin>>i;
                if(W->search(i)==NULL) {
                    cout<<"==>Invalid selection<=="<<endl;
                    break;
                }
                Record* temp = new Record();
                for(int j=0; j<W->search(i)->get_attrinds(); j++){
                    cout<<"1. Integer attribute"<<endl;
                    cout<<"2. Float attribute"<<endl;
                    cout<<"3. String attribute"<<endl;
                    cout<<"Select the type of "<<j+1<<" attribute"<<endl;
                    int p;
                    cin>>p;
                    if(p==1){
                        int val;
                        cout<<"Enter the integer attribute value : ";
                        cin>>val;
                        temp->addAttr(new integerAttribute(val));
                    }
                    else if(p==2){
                        float val;
                        cout<<"Enter the float attribute value : ";
                        cin>>val;
                        temp->addAttr(new floatAttribute(val));
                    }
                    else if(p==3){
                        string val;
                        cout<<"Enter the string attribute value : ";
                        cin>>val;
                        temp->addAttr(new stringAttribute(val));
                    }
                    else {
                        j--;
                        cout<<"==>Invalid Attribute type<=="<<endl;
                    }
                }
                W->search(i)->add_record(temp);
                cout<<"Record is added to "<<i+1<< " relation table in the list"<<endl;
            }
            break;
            case 4: {
                W->printall();
                cout<<"Select the table you want to print : ";
                int i;
                cin>>i;
                if(W->search(i)==NULL) {
                    cout<<"==>Invalid selection<=="<<endl;
                    break;
                }
                cout<<"Required Table is : "<<endl;
                W->search(i)->print();
            }
            break;
            case 5: {
                cout<<endl;
                cout<<"1. Union of two relations."<<endl;
                cout<<"2. Difference of two relations."<<endl;
                cout<<"3. Cartesian product of two relations."<<endl;
                cout<<"4. Projection of a relation."<<endl;
                cout<<"5. Selection of a relation with DNFformula."<<endl;
                cout<<"6. Rename: rename an attribute in schema."<<endl;
                cout<<"7. Natural join of two relations."<<endl;
                cout<<"8. Go back"<<endl;
                cout<<endl;
                int op;
                cout<< "-----Select an option from above menu-----"<<endl;
                cin>>op;
                if(op == 1){
                    W->printall();
                    cout<<"Select the two tables to do union : "<<endl;
                    int i, j;
                    cin>>i;
                    cin>>j;
                    if(W->search(i)==NULL || W->search(j)==NULL) {
                        cout<<"==>Invalid selection<=="<<endl;
                        break;
                    }
                    Relation* R = Union(W->search(i), W->search(j));
                    if(R == NULL){
                        cout<<"given relations are not union compatible"<<endl;
                    }
                    else {
                        cout<<"Resultant relation after union : "<<endl;
                        R->print();
                        W->insert(R);
                    }
                }
                else if(op == 2){
                    W->printall();
                    cout<<"Select the two tables to do difference : "<<endl;
                    int i, j;
                    cin>>i;
                    cin>>j;
                    if(W->search(i)==NULL || W->search(j)==NULL) {
                        cout<<"==>Invalid selection<=="<<endl;
                        break;
                    }
                    Relation* R = difference(W->search(i), W->search(j));
                    if(R == NULL){
                        cout<<"given relations are not compatible to do difference"<<endl;
                    }
                    else {
                        cout<<"Resultant relation after difference : "<<endl;
                        R->print();
                        W->insert(R);
                    }
                }
                else if(op == 3){
                    W->printall();
                    cout<<"Select the two tables to do cartesian product : "<<endl;
                    int i, j;
                    cin>>i;
                    cin>>j;
                    if(W->search(i)==NULL || W->search(j)==NULL) {
                        cout<<"==>Invalid selection<=="<<endl;
                        break;
                    }
                    Relation* R = cartesianproduct(W->search(i), W->search(j));
                    cout<<"Resultant relation after cartesian product : "<<endl;
                    R->print();
                    W->insert(R);
                }
                else if(op == 4){
                    W->printall();
                    cout<<"Select the table to do projection : "<<endl;
                    int i;
                    cin>>i;
                    if(W->search(i)==NULL) {
                        cout<<"==>Invalid selection<=="<<endl;
                        break;
                    }
                    W->search(i)->print();
                    list <string> projectattrs;
                    int k;
                    cout<<"How many project attr (attrnames should be there in relation): ";
                    cin>>k;
                    while(k--){
                        cout<<"Enter the attr name (attrname should be there in relation): ";
                        string s;
                        cin>>s;
                        projectattrs.push_back(s);
                    }
                    Relation* R = projection(W->search(i), projectattrs);
                    W->insert(R);
                    cout<<"Projection relation is : "<<endl;
                    R->print();
                }
                else if(op == 5){
                    W->printall();
                    cout<<"Select the table to do selection of records : "<<endl;
                    int i;
                    cin>>i;
                    if(W->search(i)==NULL) {
                        cout<<"==>Invalid selection<=="<<endl;
                        break;
                    }
                    W->search(i)->print();
                    DNFformula*f = new DNFformula();
                    int nc;
                    cout<<"How many clauses or conjuntions : ";
                    cin>>nc;
                    for(int j=0; j<nc; j++){
                        list<tuple<string, char, Attr*>> con;
                        int nt;
                        cout<<"How many tuples in "<<j+1<<" conjunction : ";
                        cin>>nt;
                        for(int k=0; k<nt; k++){
                            tuple <string, char, Attr*> tup;
                            string s;
                            char c;
                            cout<<"1. Integer attribute"<<endl;
                            cout<<"2. Float attribute"<<endl;
                            cout<<"3. String attribute"<<endl;
                            cout<<"Select the type of attribute in "<<k+1<<" tuple in "<<j+1<<" conjunction"<<endl;
                            int p;
                            cin>>p;
                            cout<<"Enter string : ";
                            cin>>s;
                            cout<<"operators : = for == , ! for !=, <, >, ( for <=, ) for >="<<endl;
                            cout<<"Enter char(comparision operator choose from above) : ";
                            cin>>c;
                            if(p==1){
                                int val;
                                cout<<"Enter the integer attribute value : ";
                                cin>>val;
                                tup = tuple<string, char, Attr*>(s, c, new integerAttribute(val));
                                con.push_back(tup);
                            }
                            else if(p==2){
                                float val;
                                cout<<"Enter the float attribute value : ";
                                cin>>val;
                                tup = tuple<string, char, Attr*>(s, c, new floatAttribute(val));
                                con.push_back(tup);
                            }
                            else if(p==3){
                                string val;
                                cout<<"Enter the string attribute value : ";
                                cin>>val;
                                tup = tuple<string, char, Attr*>(s, c, new stringAttribute(val));
                                con.push_back(tup);
                            }
                            else {
                                k--;
                                cout<<"==>Invalid Attribute type<=="<<endl;
                            }
                        }
                        f->ops.push_back(con);
                    }
                    Relation* R = Union(W->search(i), f);
                    W->insert(R);
                    cout<<"Selection relation is : "<<endl;
                    R->print();
                }
                else if(op == 6){
                    W->printall();
                    cout<<"Select the table to rename an attribute : "<<endl;
                    int i;
                    cin>>i;
                    if(W->search(i)==NULL) {
                        cout<<"==>Invalid selection<=="<<endl;
                        break;
                    }
                    W->search(i)->print();
                    string s1;
                    string s2;
                    cout<<"Enter the atrrname to be changed : ";
                    cin>>s1;
                    cout<<"Enter the final attrname : ";
                    cin>>s2;
                    difference(W->search(i), s1, s2);
                    cout<<"Relation with renamed attribute name : "<<endl;
                    W->search(i)->print();
                }
                else if(op == 7){
                    W->printall();
                    cout<<"Select the two tables to do natural join : "<<endl;
                    int i, j;
                    cin>>i;
                    cin>>j;
                    if(W->search(i)==NULL || W->search(j)==NULL) {
                        cout<<"==>Invalid selection<=="<<endl;
                        break;
                    }
                    W->search(i)->print();
                    W->search(j)->print();
                    list <string> joinattr;
                    int k;
                    cout<<"How many join attr (attrname should be there in both relations): ";
                    cin>>k;
                    while(k--){
                        cout<<"Enter the attr name (attrname should be there in both relations): ";
                        string s;
                        cin>>s;
                        joinattr.push_back(s);
                    }
                    Relation* R = naturaljoin(W->search(i), W->search(j), joinattr);
                    W->insert(R);
                    cout<<"Natural join is : "<<endl;
                    R->print();
                }
                else if(op == 8){
                    break;
                }
                else {
                    break;
                }
            }
            break;
            case 6: {
                delete E;
                delete D;
                //delete R1;
                //delete R2;
                //delete R5;
                delete X1;
                delete T;
                //delete RL;
                delete W;
                cout<<"==>Exited<=="<<endl;
                return 0;
            }
            break;
            default : {
                cout<<"==>Invalid option<=="<<endl;
            }
            break;
        }
        cout<<endl;
    }
    return 0;
}




// DNFformula*F;
    // tuple<string, char, Attr*> t = tuple<string, char, Attr*> ("marks", '<', new integerAttribute(100));
    // //tuple<string, char, Attr*> v = tuple<string, char, Attr*> ("student", '=', new stringAttribute("simma"));
    // list<tuple<string, char, Attr*>> l;
    // l.push_back(t);
    // //l.push_back(v);
    // F->ops.push_back(l);


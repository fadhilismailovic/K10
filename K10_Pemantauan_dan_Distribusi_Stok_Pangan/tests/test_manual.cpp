#include <iostream>
#include <cassert>
#include <vector>
#include "../src/model.hpp"
#include "../src/linked_list.hpp"
#include "../src/utils.hpp"
#include "../src/stack.hpp"
#include "../src/scoring.hpp"

static Candidate makeC(const std::string& id, const std::string& nama, double stok, double minv, double sisa, double keb, double ter, int pen, int urg) {
    Candidate c; c.id=id; c.nama=nama; c.stok=stok; c.minimum=minv; c.sisaHari=sisa; c.kebutuhan=keb; c.tersedia=ter; c.penerima=pen; c.urgensiLevel=urg; c.dataOrigin="SYNTHETIC"; c.seed=42;
    computeDerived(c);
    std::string reason; c.status = validateCandidate(c, reason); c.catatan=reason;
    return c;
}

int main() {
    int pass=0, fail=0;
    auto T=[&](bool cond, const char* name){ if(cond){ std::cout<<"[PASS] "<<name<<"\n"; pass++; } else { std::cout<<"[FAIL] "<<name<<"\n"; fail++; } };

    // empty list
    Node* head=nullptr;
    T(countNodes(head)==0, "empty list count=0");
    T(findById(head,"X")==nullptr, "find on empty returns null");
    Candidate del;
    T(deleteById(head,"X",del)==false, "delete on empty returns false");

    // single node
    insertBack(head, makeC("A","A",100,50,10,100,80,50,2));
    T(countNodes(head)==1, "single node count=1");
    T(findById(head,"A")!=nullptr, "find single node");
    Candidate old;
    Candidate upd = makeC("A","A2",90,50,10,100,80,50,2);
    T(updateById(head,"A",upd,old)==true, "update single node");
    T(head->data.nama=="A2", "update applied");

    // many nodes
    insertBack(head, makeC("B","B",80,50,10,100,80,50,2));
    insertBack(head, makeC("C","C",70,50,10,100,80,50,2));
    insertBack(head, makeC("D","D",60,50,10,100,80,50,2));
    T(countNodes(head)==4, "many nodes count=4");

    // delete positions
    T(deleteById(head,"A",del)==true && del.id=="A", "delete head");
    T(countNodes(head)==3, "count after delete head");
    T(deleteById(head,"C",del)==true && del.id=="C", "delete middle");
    T(countNodes(head)==2, "count after delete middle");
    T(deleteById(head,"D",del)==true && del.id=="D", "delete tail/end");
    T(countNodes(head)==1, "count after delete end");
    T(deleteById(head,"B",del)==true, "delete last remaining");
    T(countNodes(head)==0 && head==nullptr, "list empty after delete all");

    // duplicate ID check via find
    insertBack(head, makeC("K10-001","X",100,50,10,100,80,50,2));
    T(findById(head,"K10-001")!=nullptr, "duplicate check finds existing");
    T(findById(head,"NOPE")==nullptr, "ID not found returns null");

    // stack LIFO
    UndoStack st;
    T(isEmpty(st), "stack empty initially");
    Action a1; a1.type="ADD"; a1.after.id="A1";
    Action a2; a2.type="UPDATE"; a2.after.id="A2";
    Action a3; a3.type="DELETE"; a3.before.id="A3";
    pushAction(st,a1); pushAction(st,a2); pushAction(st,a3);
    T(stackSize(st)==3, "stack size 3");
    Action out;
    T(peekAction(st,out) && (out.after.id=="A3" || out.before.id=="A3"), "peek sees top (DELETE)");
    T(popAction(st,out) && out.type=="DELETE", "pop LIFO returns DELETE");
    T(popAction(st,out) && out.type=="UPDATE", "pop LIFO returns UPDATE");
    T(popAction(st,out) && out.type=="ADD", "pop LIFO returns ADD");
    T(isEmpty(st), "stack empty after pops");
    T(popAction(st,out)==false, "pop on empty false");
    clearStack(st);

    // scoring basics
    clearList(head);
    // two valid records for min-max
    insertBack(head, makeC("S1","S1",100,100,10,100,50,100,4)); // low stock vs min ratio 1, defisit 50
    insertBack(head, makeC("S2","S2",50,100,5,200,20,200,2));   // lower stock, higher defisit
    // add incomplete
    Candidate inc; inc.id="S3"; inc.nama="S3"; inc.status="DATA_INCOMPLETE"; inc.minimum=100;
    insertBack(head, inc);
    // add invalid
    Candidate inv = makeC("S4","S4",-1,100,5,100,50,50,2);
    insertBack(head, inv);

    hitungSemuaSkor(head);
    Node* s1=findById(head,"S1");
    Node* s2=findById(head,"S2");
    Node* s3=findById(head,"S3");
    Node* s4=findById(head,"S4");
    T(s1 && s1->data.scored, "S1 scored (VALID)");
    T(s2 && s2->data.scored, "S2 scored (VALID)");
    T(s3 && !s3->data.scored, "S3 not scored (DATA_INCOMPLETE)");
    T(s4 && !s4->data.scored, "S4 not scored (INVALID)");
    T(s2->data.s > s1->data.s, "lower stock+larger deficit gives higher S");

    std::vector<Node*> ranking = collectValidNodes(head);
    selectionSortRanking(ranking);
    T(ranking.size()==2, "ranking contains only VALID scored");
    T(ranking[0]->data.id=="S2", "ranking[0] is S2 (higher priority)");

    // linear search
    T(linearSearchById(head,"S2")==s2, "linear search finds S2");
    T(linearSearchById(head,"ZZZ")==nullptr, "linear search not found");

    // max==min case
    clearList(head);
    insertBack(head, makeC("M1","M1",100,50,10,100,50,100,2));
    insertBack(head, makeC("M2","M2",100,50,10,100,50,100,2));
    hitungSemuaSkor(head);
    Node* m1=findById(head,"M1");
    T(m1 && m1->data.skorStok==50.0, "max==min gives score 50");

    clearList(head);
    clearStack(st);

    std::cout<<"=== SUMMARY ===\n";
    std::cout<<"PASS="<<pass<<" FAIL="<<fail<<"\n";
    return fail==0?0:1;
}

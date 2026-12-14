#include <iostream>
#include <iomanip>
#include <cmath>
#include <vector>
#include <cassert>
#include "../src/model.hpp"
#include "../src/linked_list.hpp"
#include "../src/utils.hpp"
#include "../src/scoring.hpp"

static bool approx(double a, double b, double eps=1e-6) { return std::fabs(a-b) <= eps; }

static Candidate mk(const std::string& id,double stok,double minimum,double sisa,double kebutuhan,double tersedia,int penerima,int urg){
    Candidate c; c.id=id; c.nama=id; c.stok=stok; c.minimum=minimum; c.sisaHari=sisa; c.kebutuhan=kebutuhan; c.tersedia=tersedia; c.penerima=penerima; c.urgensiLevel=urg; c.dataOrigin="SYNTHETIC"; c.seed=42;
    computeDerived(c); std::string r; c.status=validateCandidate(c,r); c.catatan=r; return c;
}

int main(){
    int pass=0, fail=0;
    auto T=[&](bool cond,const char* name){ if(cond){std::cout<<"[PASS] "<<name<<"\n"; pass++;} else {std::cout<<"[FAIL] "<<name<<"\n"; fail++;} };

    // 5 deterministic test vectors (manual expected)
    Node* head=nullptr;
    // V1
    insertBack(head, mk("V1",100,100,10,100,100,100,2));
    // V2
    insertBack(head, mk("V2",50,100,5,200,50,200,4));
    // V3
    insertBack(head, mk("V3",200,100,20,50,50,50,0));
    // V4
    insertBack(head, mk("V4",0,100,1,100,0,150,3));
    // V5 (tie-ish different)
    insertBack(head, mk("V5",100,100,10,100,100,100,2)); // same as V1
    hitungSemuaSkor(head);

    Node* v1=findById(head,"V1");
    Node* v2=findById(head,"V2");
    Node* v3=findById(head,"V3");
    Node* v4=findById(head,"V4");
    Node* v5=findById(head,"V5");

    // min/max among VALID (all 5)
    // stok: 0..200, min 100, sisa 1..20, defisit 0..150, penerima 50..200
    // V1: stok=100 -> cost (200-100)/(200-0)*100=50
    T(v1 && approx(v1->data.skorStok,50.0), "V1 skorStok=50");
    // V1 rasio =1.0 ; rasio min 0 max 2.0 -> cost (2-1)/(2-0)*100=50
    T(v1 && approx(v1->data.skorRasio,50.0), "V1 skorRasio=50");
    // V1 sisa 10 range 1..20 cost (20-10)/(19)*100=52.6315789
    T(v1 && approx(v1->data.skorSisaHari, 100.0*(20.0-10.0)/(20.0-1.0)), "V1 skorSisaHari");
    // V1 defisit 0 range 0..150 urgency (0-0)/150*100=0
    T(v1 && approx(v1->data.skorDefisit,0.0), "V1 skorDefisit=0");
    // V1 penerima 100 range 50..200 urgency (100-50)/150*100=33.333...
    T(v1 && approx(v1->data.skorPenerima,100.0*(100-50)/(200-50)), "V1 skorPenerima");
    // V1 urgensi level 2 -> 50
    T(v1 && approx(v1->data.skorUrgensi,50.0), "V1 skorUrgensi=50");
    // M1 = 0.5*50 + 0.3*50 + 0.2*52.6315789 = 25 + 15 + 10.5263158 = 50.5263158
    T(v1 && approx(v1->data.m1, 0.5*50.0 + 0.3*50.0 + 0.2*(100.0*(20.0-10.0)/(20.0-1.0))), "V1 M1");
    // M2 = 0.5*0 + 0.3*33.333... + 0.2*50 = 0 + 10 + 10 = 20
    T(v1 && approx(v1->data.m2, 0.5*0.0 + 0.3*(100.0*(100-50)/(200-50)) + 0.2*50.0), "V1 M2");
    T(v1 && approx(v1->data.s, 0.5*v1->data.m1 + 0.5*v1->data.m2), "V1 S formula");

    // V2 should be high priority: stok 50 -> (200-50)/200*100=75, rasio 0.5 -> (2-0.5)/2*100=75, sisa 5 -> (20-5)/19*100=78.947368
    T(v2 && approx(v2->data.skorStok,75.0), "V2 skorStok=75");
    T(v2 && approx(v2->data.skorRasio,75.0), "V2 skorRasio=75");
    T(v2 && approx(v2->data.skorDefisit,100.0), "V2 defisit 150 => 100");
    T(v2 && approx(v2->data.skorPenerima,100.0), "V2 penerima 200 => 100");
    T(v2 && approx(v2->data.skorUrgensi,100.0), "V2 urgensi 4 => 100");
    T(v2 && approx(v2->data.m2,100.0), "V2 M2=100");

    // V3 low priority
    T(v3 && approx(v3->data.skorStok,0.0), "V3 stok max => 0");
    T(v3 && approx(v3->data.skorDefisit,0.0), "V3 defisit 0 => 0");
    T(v3 && approx(v3->data.skorUrgensi,0.0), "V3 urgensi 0 => 0");

    // V4 zero stock
    T(v4 && approx(v4->data.skorStok,100.0), "V4 stok 0 => 100");
    T(v4 && approx(v4->data.skorDefisit, 100.0*(100.0-0.0)/(150.0-0.0)), "V4 defisit 100");

    // tie case V1 vs V5 same scores -> tie-break by ID (V1 < V5) so V1 before V5 when S same
    T(v5 && approx(v5->data.s, v1->data.s), "V5 same S as V1");
    std::vector<Node*> ranking = collectValidNodes(head);
    selectionSortRanking(ranking);
    T(ranking.size()==5, "ranking size 5");
    T(ranking[0]->data.id=="V2", "rank1 V2");
    T(ranking[ranking.size()-1]->data.id=="V3", "last V3");

    // ensure tie-break deterministic (V1 before V5)
    int posV1=-1,posV5=-1;
    for(size_t i=0;i<ranking.size();++i){ if(ranking[i]->data.id=="V1") posV1=(int)i; if(ranking[i]->data.id=="V5") posV5=(int)i; }
    T(posV1!=-1 && posV5!=-1 && posV1 < posV5, "tie-break ID asc (V1 before V5)");

    // test max==min
    clearList(head);
    insertBack(head, mk("M1",100,50,10,100,50,100,2));
    insertBack(head, mk("M2",100,50,10,100,50,100,2));
    hitungSemuaSkor(head);
    Node* m1=findById(head,"M1");
    T(m1 && approx(m1->data.skorStok,50.0), "max==min stok => 50");
    T(m1 && approx(m1->data.skorPenerima,50.0), "max==min penerima => 50");

    // incomplete/invalid excluded
    clearList(head);
    Candidate bad = mk("B1", -1, 50, 10, 100, 50, 100, 2); // invalid negative
    insertBack(head, bad);
    Candidate inc; inc.id="B2"; inc.nama="B2"; inc.status="DATA_INCOMPLETE"; inc.minimum=50; inc.stok=10; inc.sisaHari=1; inc.kebutuhan=1; inc.tersedia=1; inc.penerima=1; inc.urgensiLevel=1;
    insertBack(head, inc);
    insertBack(head, mk("G1",100,50,10,100,50,100,2));
    hitungSemuaSkor(head);
    std::vector<Node*> r2 = collectValidNodes(head);
    T(r2.size()==1 && r2[0]->data.id=="G1", "only VALID ranked");

    clearList(head);
    std::cout<<"=== SUMMARY ===\n";
    std::cout<<"PASS="<<pass<<" FAIL="<<fail<<"\n";
    return fail==0?0:1;
}

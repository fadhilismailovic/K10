#include <iostream>
#include <fstream>
#include <cstdio>
#include <cassert>
#include <string>
#include "../src/model.hpp"
#include "../src/linked_list.hpp"
#include "../src/utils.hpp"
#include "../src/scoring.hpp"

static bool fileExists(const std::string& p){ std::ifstream f(p); return f.good(); }

int main(){
    int pass=0, fail=0;
    auto T=[&](bool c,const char* n){ if(c){std::cout<<"[PASS] "<<n<<"\n"; pass++;} else {std::cout<<"[FAIL] "<<n<<"\n"; fail++;} };

    // load real dataset
    Node* head=nullptr;
    LoadResult r = loadCSV("data/dataset_synthetic.csv", head);
    T(r.ok, "load dataset ok");
    T(countNodes(head)==30, "load 30 records");
    int valid=0, incomplete=0, invalid=0;
    for(Node* cur=head; cur; cur=cur->next){ if(cur->data.status=="VALID") valid++; else if(cur->data.status=="DATA_INCOMPLETE") incomplete++; else if(cur->data.status=="INVALID") invalid++; }
    T(valid==30, "all 30 VALID");
    T(incomplete==0, "0 DATA_INCOMPLETE");
    T(invalid==0, "0 INVALID");

    // round-trip save/load
    hitungSemuaSkor(head);
    std::vector<Node*> ranking = collectValidNodes(head);
    selectionSortRanking(ranking);
    bool saved = saveRankingCSV("output/test_roundtrip.csv", head);
    T(saved && fileExists("output/test_roundtrip.csv"), "save ranking csv");

    // load saved? saved has extra columns (rank, m1 etc) but our loader expects base columns; it will still load if base columns present
    Node* head2=nullptr;
    LoadResult r2 = loadCSV("output/test_roundtrip.csv", head2);
    T(r2.ok, "reload saved csv ok");
    T(countNodes(head2)==30, "reload count 30");

    // compare key fields
    bool same=true;
    Node* a=head; Node* b=head2;
    while(a && b){
        if(a->data.id!=b->data.id || a->data.nama!=b->data.nama) { same=false; break; }
        if(std::abs(a->data.stok-b->data.stok)>1e-6) { same=false; break; }
        if(std::abs(a->data.minimum-b->data.minimum)>1e-6) { same=false; break; }
        if(a->data.penerima!=b->data.penerima) { same=false; break; }
        if(a->data.urgensiLevel!=b->data.urgensiLevel) { same=false; break; }
        a=a->next; b=b->next;
    }
    T(same && a==nullptr && b==nullptr, "round-trip key fields match");

    // bad file
    Node* head3=nullptr;
    LoadResult r3 = loadCSV("data/nope.csv", head3);
    T(!r3.ok && countNodes(head3)==0, "missing file handled");

    // malformed line (unparseable number) => transactional load must fail and not replace data
    {
        std::ofstream f("output/bad.csv");
        f << "id,nama,stok_kg,minimum_kg,sisa_hari,kebutuhan_kg,tersedia_kg,penerima_orang,urgensi_level,status,data_origin,seed\n";
        f << "X1,Bad,abc,10,10,10,10,10,1,VALID,SYNTHETIC,42\n";
        f << "X2,Good,10,10,10,10,10,10,1,VALID,SYNTHETIC,42\n";
        f.close();
    }
    Node* head4=nullptr;
    // preload existing data to ensure not replaced
    LoadResult r4pre = loadCSV("data/dataset_synthetic.csv", head4);
    T(r4pre.ok && countNodes(head4)==30, "preload before bad load");
    LoadResult r4 = loadCSV("output/bad.csv", head4);
    T(!r4.ok, "bad parse file rejected (transactional)");
    T(countNodes(head4)==30, "existing data unchanged after bad load");
    T(r4.skipped==1, "skipped count 1");

    // incomplete/NA
    {
        std::ofstream f("output/incomplete.csv");
        f << "id,nama,stok_kg,minimum_kg,sisa_hari,kebutuhan_kg,tersedia_kg,penerima_orang,urgensi_level,status,data_origin,seed\n";
        f << "X1,Inc,,10,10,10,10,10,1,VALID,SYNTHETIC,42\n";
        f.close();
    }
    Node* head5=nullptr;
    LoadResult r5 = loadCSV("output/incomplete.csv", head5);
    T(r5.ok && countNodes(head5)==1 && head5->data.status=="DATA_INCOMPLETE", "empty field => DATA_INCOMPLETE");

    clearList(head); clearList(head2); clearList(head3); clearList(head4); clearList(head5);
    std::cout<<"=== SUMMARY ===\n";
    std::cout<<"PASS="<<pass<<" FAIL="<<fail<<"\n";
    return fail==0?0:1;
}

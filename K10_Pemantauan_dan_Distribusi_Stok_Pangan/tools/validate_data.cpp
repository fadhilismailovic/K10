#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <cmath>
#include <map>

struct R {
    std::string id,nama,status,origin;
    double stok=0,minimum=0,sisa=0,kebutuhan=0,tersedia=0,defisit=0,rasio=0;
    int penerima=0, urg=0, seed=0;
};

static std::vector<std::string> splitCSV(const std::string& line){
    std::vector<std::string> out; std::string cur; bool q=false;
    for(char c: line){ if(c=='"') q=!q; else if(c==','&&!q){ out.push_back(cur); cur.clear(); } else cur.push_back(c); }
    out.push_back(cur); return out;
}
static std::string trim(const std::string& s){ size_t a=0,b=s.size(); while(a<b && isspace((unsigned char)s[a]))++a; while(b>a&&isspace((unsigned char)s[b-1]))--b; return s.substr(a,b-a);} 

static double mean(const std::vector<double>& v){ double s=0; for(double x:v) s+=x; return v.empty()?0:s/v.size(); }
static double median(std::vector<double> v){ if(v.empty()) return 0; std::sort(v.begin(),v.end()); size_t n=v.size(); return n%2? v[n/2] : (v[n/2-1]+v[n/2])/2.0; }

int main(int argc,char**argv){
    std::string path = argc>1?argv[1]:"data/dataset_synthetic.csv";
    std::ifstream in(path);
    if(!in){ std::cerr<<"FAIL open\n"; return 1; }
    std::string line; std::getline(in,line);
    std::vector<R> rows; std::map<std::string,int> idc;
    int lineNo=1; int bad=0;
    while(std::getline(in,line)){
        lineNo++; if(trim(line).empty()) continue;
        auto c=splitCSV(line);
        if(c.size()<12){ std::cout<<"BAD_COLS line="<<lineNo<<"\n"; bad++; continue; }
        R r; r.id=trim(c[0]); r.nama=trim(c[1]);
        r.stok=std::stod(c[2]); r.minimum=std::stod(c[3]); r.sisa=std::stod(c[4]);
        r.kebutuhan=std::stod(c[5]); r.tersedia=std::stod(c[6]); r.penerima=std::stoi(c[7]); r.urg=std::stoi(c[8]);
        r.status=trim(c[9]); r.origin=trim(c[10]); r.seed=std::stoi(c[11]);
        r.defisit = std::max(0.0, r.kebutuhan-r.tersedia);
        r.rasio = r.minimum>0? r.stok/r.minimum : -1;
        rows.push_back(r); idc[r.id]++;
    }
    std::cout<<"rows="<<rows.size()<<"\n";
    int valid=0,inc=0,inv=0; int originOk=0, seedOk=0;
    for(auto &r: rows){ if(r.status=="VALID")valid++; else if(r.status=="DATA_INCOMPLETE")inc++; else if(r.status=="INVALID")inv++; if(r.origin=="SYNTHETIC")originOk++; if(r.seed==42)seedOk++; }
    std::cout<<"valid="<<valid<<" incomplete="<<inc<<" invalid="<<inv<<"\n";
    std::cout<<"origin_SYNTHETIC="<<originOk<<" seed42="<<seedOk<<"\n";
    int dup=0; for(auto &kv:idc) if(kv.second>1){ dup++; std::cout<<"DUP "<<kv.first<<"="<<kv.second<<"\n"; }
    std::cout<<"dup_ids="<<dup<<"\n";
    // ranges
    auto stat=[&](const std::string& name, const std::vector<double>& v){
        auto mn = *std::min_element(v.begin(),v.end());
        auto mx = *std::max_element(v.begin(),v.end());
        std::cout<<std::fixed<<std::setprecision(4)<<name<<" min="<<mn<<" max="<<mx<<" mean="<<mean(v)<<" median="<<median(v)<<"\n";
    };
    std::vector<double> stok,minimum,sisa,keb,ter,def,rasio,pen; std::vector<double> urg;
    for(auto &r:rows){ stok.push_back(r.stok); minimum.push_back(r.minimum); sisa.push_back(r.sisa); keb.push_back(r.kebutuhan); ter.push_back(r.tersedia); def.push_back(r.defisit); rasio.push_back(r.rasio); pen.push_back(r.penerima); urg.push_back(r.urg);} 
    stat("stok",stok); stat("minimum",minimum); stat("sisa_hari",sisa); stat("kebutuhan",keb); stat("tersedia",ter); stat("defisit",def); stat("rasio",rasio); stat("penerima",pen); stat("urgensi",urg);
    // constraints
    int badMin=0,badNeg=0,badUrg=0,badTer=0;
    for(auto &r:rows){ if(r.minimum<=0) badMin++; if(r.stok<0||r.minimum<0||r.sisa<0||r.kebutuhan<0||r.tersedia<0||r.penerima<0) badNeg++; if(r.urg<0||r.urg>4) badUrg++; if(r.tersedia>r.stok+1e-9) badTer++; }
    std::cout<<"bad_min="<<badMin<<" bad_neg="<<badNeg<<" bad_urg_range="<<badUrg<<" bad_tersedia_gt_stok="<<badTer<<"\n";
    // urgency distribution
    std::map<int,int> uc; for(auto &r:rows) uc[r.urg]++;
    std::cout<<"urgency_dist:"; for(auto &kv:uc) std::cout<<" "<<kv.first<<"="<<kv.second; std::cout<<"\n";
    return 0;
}

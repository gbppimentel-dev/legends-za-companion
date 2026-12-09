#include "za_living_dex.h"
#include <cassert>
#include <fstream>
#include <iostream>
using namespace za;using namespace za::living;
int main(int argc,char**argv){
 assert(Variants(666).size()==20);assert(Variants(670).size()==6);assert(Variants(449).size()==2);
 int extra=0;for(int s=1;s<=1025;++s)extra+=Variants(s).size()-1;assert(extra==88);
 assert(Number(1,0,2)=="No. 001 - A");assert(Number(1,1,2)=="No. 001 - B");assert(Number(17,19,20)=="No. 017 - T");
 for(int s:{6,666,718,999})for(int f=0;f<20;++f)for(int g=-1;g<2;++g){auto id=Id(s,f,g);assert(Species(id)==s&&Form(id)==f&&Gender(id)==g);}
 assert(MatchesFilter(0,2,2)&&!MatchesFilter(1,2,2));assert(!MatchesFilter(0,2,4)&&MatchesFilter(1,0,4));assert(MatchesFilter(0,2,1));
 Save save;save.valid=true;save.party[0].present=true;save.party[0].species=152;save.party[0].pid=1;save.party[0].encryption_constant=1;
 auto boxes=std::make_shared<std::vector<Save::BoxEntry>>();boxes->push_back({0,0,666,0,2,2,"",0,false});boxes->push_back({0,1,666,1,3,3,"",1,true});
 boxes->push_back({0,2,668,0,4,4,"",0,false});save.box_entries=boxes;
 auto o=Ownership(save);assert(o.Count(Id(666,0))==1&&o.Count(Id(666,1))==0);assert(o.Count(Id(668,0,0))==1&&o.Count(Id(668,0,1))==0);
 save.dex_caught_forms[666]=(1u<<1);assert(Historical(save,Id(666,1))==2&&Historical(save,Id(666,2))==0);
 // An owned form never satisfies another form, and current ownership can disappear while caught remains.
 LiveSnapshot live;live.party_valid=true;live.party[0].present=true;live.party[0].species=158;live.party[0].pid=5;live.party[0].encryption_constant=5;
 live.owned_boxes_live=true;live.owned_boxes=std::make_shared<std::vector<Save::BoxEntry>>();
 auto fresh=Snapshot(save,live);auto none=Ownership(fresh);assert(none.Count(Id(666,0))==0&&none.Count(Id(152))==0&&none.Count(Id(158))==1);assert(Historical(fresh,Id(666,1))==2);
 // A party/box transfer captured between reads cannot double-count the same PID+EC.
 auto same=std::make_shared<std::vector<Save::BoxEntry>>();same->push_back({0,0,158,0,5,5,"",0,false});live.owned_boxes=same;
 assert(Ownership(Snapshot(save,live)).Count(Id(158))==1);
 // Mega forms normalize to their persistent base variant, not to another regional form.
 assert(PersistentForm(26,2)==0&&PersistentForm(26,1)==1&&PersistentForm(801,3)==1&&PersistentForm(670,6)==5);
 if(argc>1){std::ifstream f(argv[1],std::ios::binary);std::vector<u8> bytes((std::istreambuf_iterator<char>(f)),{});auto real=Parse(bytes);assert(real.valid&&real.hash_ok);auto own=Ownership(real);assert(own.Count(Id(150))==1);assert(own.Count(Id(666,0))==1&&own.Count(Id(666,6))==0);assert(own.Count(Id(649))==4);assert(own.Count(Id(649,1))==0);assert(own.Count(Id(350))==1);assert(own.Count(Id(711,1))==1&&own.Count(Id(711,0))==0);int n=0;for(auto [k,v]:own.exact)if(v)++n;assert(n==29);assert(own.Count(Id(801,1))==1);std::cout<<"Real save: "<<n<<" exact living entries, four Genesect counted as one entry.\n";}
 std::cout<<"PASS: 452-entry policy; stable IDs and suffixes; exact forms/genders; eggs excluded; current removals; historical form masks; live overrides; deduplicated transfers.\n";
}

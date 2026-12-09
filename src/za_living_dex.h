#pragma once
#include "za_save.h"
#include "za_live.h"
#include <algorithm>
#include <cstdio>
#include <set>
#include <unordered_map>
namespace za::living {
struct Variant {int form=0,gender=-1;std::string name;};
inline std::vector<Variant> Variants(int species,int fallback=0){switch(species){
case 26:return {{0,-1,"Kantonian"},{1,-1,"Alolan"}};
case 52:return {{0,-1,"Standard"},{1,-1,"Alolan"},{2,-1,"Galarian"}};
case 53:return {{0,-1,"Standard"},{1,-1,"Alolan"}};
case 79:return {{0,-1,"Standard"},{1,-1,"Galarian"}};
case 80:return {{0,-1,"Standard"},{2,-1,"Galarian"}};
case 83:return {{0,-1,"Standard"},{1,-1,"Galarian"}};
case 105:return {{0,-1,"Standard"},{1,-1,"Alolan"}};
case 122:return {{0,-1,"Standard"},{1,-1,"Galarian"}};
case 199:return {{0,-1,"Standard"},{1,-1,"Galarian"}};
case 211:return {{0,-1,"Standard"},{1,-1,"Hisuian"}};
case 449:return {{0,0,"Male"},{0,1,"Female"}};
case 450:return {{0,0,"Male"},{0,1,"Female"}};
case 479:return {{0,-1,"Standard"},{1,-1,"Heat Rotom"},{2,-1,"Wash Rotom"},{3,-1,"Frost Rotom"},{4,-1,"Fan Rotom"},{5,-1,"Mow Rotom"}};
case 562:return {{0,-1,"Standard"},{1,-1,"Galarian"}};
case 618:return {{0,-1,"Standard"},{1,-1,"Galarian"}};
case 647:return {{0,-1,"Ordinary"},{1,-1,"Resolute"}};
case 649:return {{0,-1,"Standard"},{1,-1,"Douse Drive"},{2,-1,"Shock Drive"},{3,-1,"Burn Drive"},{4,-1,"Chill Drive"}};
case 666:return {{0,-1,"Icy Snow Pattern"},{1,-1,"Polar Pattern"},{2,-1,"Tundra Pattern"},{3,-1,"Continental Pattern"},{4,-1,"Garden Pattern"},{5,-1,"Elegant Pattern"},{6,-1,"Meadow Pattern"},{7,-1,"Modern Pattern"},{8,-1,"Marine Pattern"},{9,-1,"Archipelago Pattern"},{10,-1,"High Plains Pattern"},{11,-1,"Sandstorm Pattern"},{12,-1,"River Pattern"},{13,-1,"Monsoon Pattern"},{14,-1,"Savanna Pattern"},{15,-1,"Sun Pattern"},{16,-1,"Ocean Pattern"},{17,-1,"Jungle Pattern"},{18,-1,"Fancy Pattern"},{19,-1,"Poké Ball Pattern"}};
case 668:return {{0,0,"Male"},{0,1,"Female"}};
case 669:return {{0,-1,"Red Flower"},{1,-1,"Yellow Flower"},{2,-1,"Orange Flower"},{3,-1,"Blue Flower"},{4,-1,"White Flower"}};
case 670:return {{0,-1,"Red Flower"},{1,-1,"Yellow Flower"},{2,-1,"Orange Flower"},{3,-1,"Blue Flower"},{4,-1,"White Flower"},{5,-1,"Eternal Flower"}};
case 671:return {{0,-1,"Red Flower"},{1,-1,"Yellow Flower"},{2,-1,"Orange Flower"},{3,-1,"Blue Flower"},{4,-1,"White Flower"}};
case 676:return {{0,-1,"Natural"},{1,-1,"Heart Trim"},{2,-1,"Star Trim"},{3,-1,"Diamond Trim"},{4,-1,"Debutante Trim"},{5,-1,"Matron Trim"},{6,-1,"Dandy Trim"},{7,-1,"La Reine Trim"},{8,-1,"Kabuki Trim"},{9,-1,"Pharaoh Trim"}};
case 678:return {{0,0,"Male"},{1,1,"Female"}};
case 705:return {{0,-1,"Standard"},{1,-1,"Hisuian"}};
case 706:return {{0,-1,"Standard"},{1,-1,"Hisuian"}};
case 710:return {{0,-1,"Average Size"},{1,-1,"Small Size"},{2,-1,"Large Size"},{3,-1,"Super Size"}};
case 711:return {{0,-1,"Average Size"},{1,-1,"Small Size"},{2,-1,"Large Size"},{3,-1,"Super Size"}};
case 713:return {{0,-1,"Standard"},{1,-1,"Hisuian"}};
case 718:return {{2,-1,"10% Forme"},{3,-1,"50% Forme"}};
case 720:return {{0,-1,"Confined"},{1,-1,"Unbound"}};
case 801:return {{0,-1,"Standard"},{1,-1,"Original Color"}};
case 849:return {{0,-1,"Amped Form"},{1,-1,"Low Key"}};
case 876:return {{0,0,"Male"},{1,1,"Female"}};
case 931:return {{0,-1,"Green"},{1,-1,"Blue"},{2,-1,"Yellow"},{3,-1,"White"}};
case 978:return {{0,-1,"Curly"},{1,-1,"Droopy"},{2,-1,"Stretchy"}};
case 999:return {{0,-1,"Chest"},{1,-1,"Roaming"}};
default:return {{fallback,-1,{}}};}}
inline int Id(int species,int form=0,int gender=-1){return species+2048*form+65536*(gender+1);}
inline int Species(int id){return id%2048;}
inline int Form(int id){return (id/2048)%32;}
inline int Gender(int id){return id/65536-1;}
inline bool MajorGender(int s){return s==449||s==450||s==668||s==678||s==876;}
inline int PersistentForm(int species,int form){
 if(species==718){if(form==0||form>=3)return 3;return 2;}
 if(species==26&&form>=2)return 0;
 if(species==80&&form==1)return 0;
 if(species==670&&form==6)return 5;
 if(species==678&&form>=2)return form-2;
 if(species==801&&form>=2)return form-2;
 if(species==978&&form>=3)return form-3;
 const auto variants=Variants(species);
 for(const auto& v:variants)if(v.form==form)return form;
 return 0;
}
inline std::string Number(int number,int ordinal=0,int count=1){char out[40];std::snprintf(out,sizeof(out),"No. %03d",number);std::string text=out;
 if(count>1){std::string suffix;for(int n=ordinal+1;n>0;n=(n-1)/26)suffix.insert(suffix.begin(),char('A'+(n-1)%26));text+=" - "+suffix;}return text;}
inline Save Snapshot(Save save,const LiveSnapshot& live){
    if(live.party_valid){std::copy(live.party.begin(),live.party.end(),save.party);save.party_count=live.party_count;}
    if(live.owned_boxes_live&&live.owned_boxes)save.box_entries=live.owned_boxes;
    else if(live.box_live&&live.box_valid){
        auto entries=std::make_shared<std::vector<za::Save::BoxEntry>>();
        if(save.box_entries)for(const auto& e:*save.box_entries)if(e.box!=live.box_view_index)entries->push_back(e);
        for(int i=0;i<30;++i){const auto& e=live.box_view[i];if(e.present)entries->push_back({za::u16(live.box_view_index),za::u16(i),e.internal_species,e.form,e.pid,e.encryption_constant,e.nickname,e.gender,e.egg});}
        save.box_entries=std::move(entries);
    }return save;
}
inline bool MatchesFilter(int owned,int historical,int filter){const bool caught=historical==2||owned>0,seen=historical>0||owned>0;return !((filter==1&&!caught)||(filter==2&&owned>0)||(filter==3&&(!seen||caught))||(filter==4&&owned==0));}
struct Ownership {
 std::unordered_map<int,int> exact;
 std::set<std::pair<u32,u32>> identities;
 void Add(int species,int form,int gender,bool present,bool egg,u32 pid,u32 ec){
  if(!present||egg||species<1||species>1025||!identities.emplace(pid,ec).second)return;
  ++exact[Id(species,PersistentForm(species,form),MajorGender(species)?gender:-1)];
 }
 explicit Ownership(const Save& save){
  for(const auto& p:save.party)Add(p.species,p.form,p.gender,p.present,p.egg,p.pid,p.encryption_constant);
  if(save.box_entries)for(const auto& p:*save.box_entries)Add(NationalSpecies(p.species),p.form,p.gender,true,p.egg,p.pid,p.ec);
 }
 int Count(int id,bool mega=false)const{
  int species=Species(id),form=Form(id),gender=Gender(id);
  if(mega){form=PersistentForm(species,form);if(MajorGender(species)&&gender<0){if(species==678)gender=form;}}
  if(MajorGender(species)&&gender<0){int n=0;for(int g=0;g<2;++g){auto i=exact.find(Id(species,form,g));if(i!=exact.end())n+=i->second;}return n;}
  auto it=exact.find(Id(species,form,gender));return it==exact.end()?0:it->second;
 }
};
inline int Historical(const Save& save,int id,bool mega=false){
 int s=Species(id),f=mega?PersistentForm(s,Form(id)):Form(id);
 if(s<1||s>1025||f<0||f>=32)return 0;
 if(save.dex_caught_forms[s]&(1u<<f))return 2;
 return (save.dex_seen_forms[s]&(1u<<f))?1:0;
}
}

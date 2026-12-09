#include "../src/0100F43008C44000.cpp"
#include <cassert>
#include <fstream>
#include <iostream>
struct Output {
 std::unordered_map<std::string,int64_t> numbers;
 std::unordered_map<std::string,std::string> text;
 EdenDsmodHostApi Host(){EdenDsmodHostApi h{};h.userdata=this;
 h.publish_i64=[](void*p,const char*n,int64_t v){static_cast<Output*>(p)->numbers[n]=v;};
 h.publish_text=[](void*p,const char*n,const char*v){static_cast<Output*>(p)->text[n]=v;};return h;}
};
int main(int argc,char**argv){
 Instance inst;Output out;auto host=out.Host();
 PublishNavigation(inst,host,"dex",2);
 PublishNavigation(inst,host,"evolutions",2);
 PublishNavigation(inst,host,"locations",2);
 assert(inst.back_history==std::vector<std::string>({"dex","evolutions"}));
 assert(OnAction(&inst,"nav_back",0));assert(inst.back_target=="evolutions");
 PublishNavigation(inst,host,"locations",2);assert(out.numbers["za.back.destination"]==12);
 PublishNavigation(inst,host,"evolutions",2);assert(inst.back_destination==0&&inst.back_history.size()==1);
 assert(OnAction(&inst,"nav_back",0));PublishNavigation(inst,host,"dex",2);assert(inst.back_history.empty());
 // Reloading a detail page without history still has a contextual parent.
 Instance fresh;PublishNavigation(fresh,host,"moves",2);assert(OnAction(&fresh,"nav_back",0));assert(fresh.back_target=="team");
 // Every top-level destination is available without opening a menu.
 for(int i=1;i<=8;++i){assert(OnAction(&inst,"nav_goto",i));assert(inst.nav_destination==i&&!inst.nav_menu);PublishNavigation(inst,host,kNavPages[i-1],2);assert(inst.nav_destination==0);}
 assert(!OnAction(&inst,"nav_goto",0)&&!OnAction(&inst,"nav_goto",9));
 // A top-level switch starts a fresh path; it cannot return into a stale detail panel.
 PublishNavigation(inst,host,"moves",2);PublishNavigation(inst,host,"team",2);assert(inst.back_history.empty());
 za::Assets::Mission mission;mission.id="msg_mainquest_title_01_05";mission.work="SYS_WORK_MAINQUEST_01_05";
 mission.objectives="- First\n- Complete three side missions, using the icons on your map as your guide\n- Finish";
 mission.goals={{"first","First"},{"middle","Complete three side missions, using the icons on your map as your guide"},{"last","Finish"}};
 mission.stages={{10,"first"},{20,"first"},{30,"middle"},{40,"middle"},{70,"last"}};
 za::Save save;save.quest_work[QuestHash(mission.work)]=35;assert(MissionState(mission,save)==2&&MissionWorkValue(mission,save)==35);
 auto highlighted=[&](int value){out.text.clear();out.numbers.clear();PublishMissionRows(host,inst.assets,2,"quest",mission,30,true,value);std::vector<std::string> rows;for(int i=0;i<out.numbers["quest.rows"];++i)if(out.numbers["quest."+std::to_string(i)+".style"]==5)rows.push_back(out.text["quest."+std::to_string(i)+".text"]);return rows;};
 auto lines=highlighted(35);assert(lines.size()>1&&lines[0].find("Complete three")!=std::string::npos);for(auto& line:lines)assert(line.find("Finish")==std::string::npos);
 assert(highlighted(255).empty()&&highlighted(1).empty()&&highlighted(-1).empty());assert(highlighted(70)==std::vector<std::string>{"- Finish"});
 assert(highlighted(45)[0].find("Complete three")!=std::string::npos);
 mission.stages.clear();assert(highlighted(35).empty());
 if(argc>1){std::ifstream f(argv[1],std::ios::binary);std::vector<za::u8> bytes((std::istreambuf_iterator<char>(f)),{});auto real=za::Parse(bytes);assert(real.valid&&real.hash_ok);std::cout<<"Read-only current-save fixture: "<<real.quest_work.size()<<" quest values\n";}
 std::cout<<"PASS: nested Back history, all eight destinations, tab history reset, quest thresholds, wrapping, completed/unstarted/unknown objectives\n";
}

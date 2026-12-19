#include "parser.hpp"
#include <utility>
#include <algorithm>
#include <initializer_list>
#include <sstream>

namespace {
bool digits(std::string_view s) {
    return !s.empty() && s.find_first_not_of("0123456789") == s.npos;
}

// UTC convention, years 2000..2099. 10957 days separate 1970 and 2000.
bool parse_time(std::string_view d,std::string_view t,long long& seconds){
    if(d.size()!=6 || t.size()!=6 || !digits(d) || !digits(t)) return false;
    auto two=[](std::string_view s,int i){return 10*(s[i]-'0')+s[i+1]-'0';};
    int y=two(d,0),m=two(d,2),day=two(d,4);
    int h=two(t,0),minute=two(t,2),sec=two(t,4);
    if(m<1 || m>12 || day<1 || h>23 || minute>59 || sec>59) return false;
    constexpr int start[]={0,31,59,90,120,151,181,212,243,273,304,334,365};
    bool leap=y%4==0;
    if(day>start[m]-start[m-1]+(m==2 && leap)) return false;
    long long days=10957+365*y+(y+3)/4+start[m-1]+(m>2 && leap)+day-1;
    seconds=days*86400+h*3600+minute*60+sec;
    return true;
}

// Ordered literal fragments from HDFS_v1/preprocessed/HDFS.log_templates.csv.
// A wildcard consumes zero or more characters. Prefer specific frequent events.
bool matches(std::string_view text,std::initializer_list<std::string_view> parts){
    for(auto piece:parts){
        auto pos=text.find(piece);
        if(pos==text.npos) return false;
        text.remove_prefix(pos+piece.size());
    }
    return true;
}
std::string classify(std::string_view text){
    if(matches(text, {"Receiving block","src:","dest:"})) return "E5";
    if(matches(text, {"PacketResponder","for block","terminating"})) return "E11";
    if(matches(text, {"Received block","of size","from"})) return "E9";
    if(matches(text, {"BLOCK* NameSystem","addStoredBlock: blockMap updated:","is added to","size"})) return "E26";
    if(matches(text, {"Verification succeeded for"})) return "E2";
    if(matches(text, {"Deleting block","file"})) return "E21";
    if(matches(text, {"BLOCK* NameSystem","allocateBlock:"})) return "E22";
    if(matches(text, {"BLOCK* NameSystem","delete:","is added to invalidSet of"})) return "E23";
    if(matches(text, {"Served block","to"})) return "E3";
    if(matches(text, {"Received block","src:","dest:","of size"})) return "E6";
    if(matches(text, {"PacketResponder","for block","Interrupted"})) return "E8";
    if(matches(text, {"PacketResponder","Exception"})) return "E10";
    if(matches(text, {"Adding an already existing block"})) return "E1";
    if(matches(text, {"Got exception while serving","to"})) return "E4";
    if(matches(text, {"writeBlock","received exception"})) return "E7";
    if(matches(text, {":Exception writing block","to mirror"})) return "E12";
    if(matches(text, {"Receiving empty packet for block"})) return "E13";
    if(matches(text, {"Exception in receiveBlock for block"})) return "E14";
    if(matches(text, {"Changing block file offset of block","from","to","meta file offset to"})) return "E15";
    if(matches(text, {":Transmitted block","to"})) return "E16";
    if(matches(text, {":Failed to transfer","to","got"})) return "E17";
    if(matches(text, {"Starting thread to transfer block","to"})) return "E18";
    if(matches(text, {"Reopen Block"})) return "E19";
    if(matches(text, {"Unexpected error trying to delete block","BlockInfo not found in volumeMap"})) return "E20";
    if(matches(text, {"BLOCK* Removing block","from neededReplications as it does not belong to any file"})) return "E24";
    if(matches(text, {"BLOCK* ask","to replicate","to"})) return "E25";
    if(matches(text, {"BLOCK* NameSystem","addStoredBlock: Redundant addStoredBlock request received for","on","size"})) return "E27";
    if(matches(text, {"BLOCK* NameSystem","addStoredBlock: addStoredBlock request received for","on","size","But it does not belong to any file"})) return "E28";
    if(matches(text, {"PendingReplicationMonitor timed out block"})) return "E29";
    return "UNKNOWN";
}
}
LogEntry parse_line(std::string_view line) {
    auto token=[&](){
        auto pos=line.find_first_not_of(" \t");
        if(pos==line.npos) {line={};return line;}
        line.remove_prefix(pos);
        auto n=line.find_first_of(" \t");
        auto word=line.substr(0,n);
        line.remove_prefix(word.size());
        return word;
    };
    auto original=line;
    auto d=token(),t=token(),pid=token(),level=token(),component=token();
    LogEntry e;
    if (!digits(pid) || level.empty() || level.find_first_not_of("ABCDEFGHIJKLMNOPQRSTUVWXYZ")!=level.npos ||
        component.size()<2 || component.back()!=':' || !parse_time(d,t,e.timestamp)) return {};
    auto start_msg=line.find_first_not_of(" \t\r");
    if(start_msg==line.npos) return {};
    auto msg=line.substr(start_msg);
    e.valid = true;
    e.level = level;
    e.event_id = classify(original);
    for (std::size_t pos=0; (pos=msg.find("blk_",pos))!=msg.npos;) {
        const auto start=pos;
        pos+=4;
        if (pos<msg.size() && msg[pos]=='-') ++pos;
        const auto first=pos;
        while (pos<msg.size() && msg[pos]>='0' && msg[pos]<='9') ++pos;
        if (first==pos) continue;
        const auto id=msg.substr(start,pos-start);
        if (std::find(e.block_ids.begin(),e.block_ids.end(),id)==e.block_ids.end())
            e.block_ids.emplace_back(id);
    }
    return e;
}

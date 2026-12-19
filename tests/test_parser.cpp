#include "parser.hpp"
#include <iostream>
#define CHECK(x) do { if(!(x)){std::cerr<<"Fail: "<<#x<<'\n';return 1;} } while(false)
int main(){
    auto a=parse_line("081109 203519 143 INFO dfs.DataNode$DataXceiver: Receiving block blk_-101 src: /host:1 dest: /node:2");
    CHECK(a.valid && a.timestamp==1226262919 && a.level=="INFO" && a.event_id=="E5");
    CHECK(a.block_ids.size()==1 && a.block_ids[0]=="blk_-101");
    auto b=parse_line("080229 000000 1 WARN dfs.N: blk_1 blk_-2 blk_1 blk_- blk_");
    CHECK(b.valid && b.event_id=="UNKNOWN" && b.block_ids.size()==2 && b.block_ids[1]=="blk_-2");
    auto c=parse_line("081109 203520 1 INFO dfs.N: new message");
    CHECK(c.valid && c.block_ids.empty() && c.event_id=="UNKNOWN");
    CHECK(!parse_line("malformed line").valid);
    CHECK(!parse_line("090229 000000 1 WARN dfs.N: invalid").valid);
    CHECK(!parse_line("081109 240000 1 INFO dfs.N: invalid").valid);
    CHECK(!parse_line("081109 235959 x INFO dfs.N: invalid").valid);
    CHECK(!parse_line("081109 235959 1 INFO dfs.N:  ").valid);
    CHECK(!parse_line("081109 235959 1 INFO dfs.N no-colon").valid);
    CHECK(parse_line("081109 204005 35 INFO dfs.FSNamesystem: BLOCK* NameSystem.addStoredBlock: blockMap updated: test is added to blk_1 size 12").event_id=="E26");
    auto last = parse_line("081231 235959 1 INFO dfs.N: end");
    auto next = parse_line("090101 000000 1 INFO dfs.N: start");
    CHECK(last.valid && next.valid);
    CHECK(next.timestamp - last.timestamp == 1);
}


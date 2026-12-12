#include "Vdma.h"
#include <array>
#include <cassert>
#include <cstdint>
#include <random>
#include <fstream>
#include <iostream>
int main(){
 Vdma d;std::array<uint32_t,256> mem{},ref{};
 unsigned beats=0,ends=0,stalls=0;
 auto tick=[&](){d.clk=0;d.eval();d.rd_data=mem[d.rd_addr];d.eval();if(d.wr_en){mem[d.wr_addr]=d.wr_data;++beats;if(d.burst_end)++ends;}if(d.busy&&!d.ready)++stalls;d.clk=1;d.eval();};
 d.reset=1;d.start=0;d.ack=0;d.inject_fault=0;d.ready=0;tick();d.reset=0;
 auto start=[&](unsigned s,unsigned t,unsigned n,unsigned b){d.src=s;d.dst=t;d.count=n;d.burst=b;d.start=1;tick();d.start=0;};
 auto ack=[&](){d.ack=1;tick();d.ack=0;assert(!d.irq);};
 std::mt19937 rng(2026);std::array<unsigned,16> bins{};
 for(unsigned i=0;i<1000;i++){
 for(auto &x:mem)x=rng();ref=mem;
 unsigned n=1+rng()%64,s=rng()%(129-n),t=128+rng()%(129-n),b=1+rng()%15;
 for(unsigned j=0;j<n;j++)ref[t+j]=ref[s+j];
 unsigned old=beats,e=ends;start(s,t,n,b);assert(d.busy&&!d.error);
 for(unsigned c=0;c<1024&&d.busy;c++){d.ready=(rng()%4)!=0;tick();}
 assert(!d.busy&&d.irq&&!d.error);assert(mem==ref);assert(beats-old==n);assert(ends-e==(n+b-1)/b);++bins[b];ack();
 }
 unsigned invalid=0;
 for(auto a: {std::array<unsigned,4>{0,128,0,4},{250,0,10,4},{0,250,10,4},{0,128,4,0},{0,1,4,2}}){
 auto before=mem;start(a[0],a[1],a[2],a[3]);assert(!d.busy&&d.error&&d.irq&&mem==before);++invalid;ack();}
 d.ready=1;start(0,128,8,4);tick();auto before=mem;d.inject_fault=1;tick();d.inject_fault=0;assert(!d.busy&&d.error&&d.irq&&mem==before);ack();
 for(unsigned b=1;b<=15;b++)assert(bins[b]>0);
 assert(stalls>0);d.final();
 std::ofstream f("coverage.json");f<<"{\"random_transfers\":1000,\"invalid_requests\":"<<invalid<<",\"injected_faults\":1,\"stall_cycles\":"<<stalls<<",\"burst_bins\":[";for(unsigned b=1;b<=15;b++){if(b>1)f<<",";f<<bins[b];}f<<"]}\n";
 std::cout<<"PASS: 1000 randomized transfers, 15 burst bins, 5 invalid requests and injected fault\n";
}

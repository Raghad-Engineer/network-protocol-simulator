#include "nps/simulator.hpp"
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
int failures=0;
void check(bool ok,const char* name){std::cout<<(ok?"[PASS] ":"[FAIL] ")<<name<<'\n';if(!ok)++failures;}
int main(){
 {nps::Network n;n.add_link("A","B",2);n.add_link("B","C",3);n.add_link("A","C",9);auto r=n.shortest_path("A","C");check(r&&r->nodes.size()==3,"Dijkstra selects the lower-latency route");check(r&&std::abs(r->total_latency_ms-5)<1e-9,"Route latency is calculated correctly");}
 {nps::Network n;n.add_link("A","B",1);n.add_link("B","C",1);n.set_link_enabled("B","C",false);check(!n.shortest_path("A","C"),"Disabled links are excluded");}
 {nps::Network n;n.add_link("A","B",4);nps::Simulator s(std::move(n));auto r=s.transmit({1,"A","B",256,4});check(r.status==nps::PacketStatus::Delivered,"Packet is delivered");check(std::abs(r.latency_ms-4)<1e-9,"Packet latency is recorded");}
 {nps::Network n;n.add_link("A","B",1,1.0);nps::Simulator s(std::move(n));check(s.transmit({2,"A","B",64,4}).status==nps::PacketStatus::Dropped,"100% loss drops packet");}
 {nps::Network n;n.add_link("A","B",1);n.add_link("B","C",1);nps::Simulator s(std::move(n));check(s.transmit({3,"A","C",64,1}).status==nps::PacketStatus::TtlExpired,"Insufficient TTL expires packet");}
 {nps::Network n;bool threw=false;try{n.add_link("A","B",-1);}catch(const std::invalid_argument&){threw=true;}check(threw,"Negative latency is rejected");}
 if(failures){std::cerr<<failures<<" test(s) failed.\n";return EXIT_FAILURE;}std::cout<<"All tests passed.\n";return EXIT_SUCCESS;
}

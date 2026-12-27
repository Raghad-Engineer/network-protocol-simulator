#include "nps/simulator.hpp"
#include <iomanip>
#include <iostream>
#include <utility>
int main() {
 using namespace nps;
 Network net;
 net.add_link("PC-A","R1",2.0,0.02); net.add_link("R1","R2",5.0,0.01);
 net.add_link("R2","PC-B",2.0,0.00); net.add_link("R1","R3",3.0,0.05);
 net.add_link("R3","PC-B",8.0,0.02);
 Simulator sim(std::move(net),2026);
 std::cout<<"=== Network Protocol Simulator ===\nDemo topology: PC-A to PC-B\n\n";
 for(std::uint64_t id=1;id<=10;++id) {
  auto r=sim.transmit({id,"PC-A","PC-B",1024,8});
  std::cout<<"Packet #"<<r.packet_id<<" | "<<to_string(r.status)<<" | "<<std::fixed<<std::setprecision(2)<<r.latency_ms<<" ms\n  Route: ";
  for(std::size_t i=0;i<r.path.size();++i){if(i)std::cout<<" -> ";std::cout<<r.path[i];}
  std::cout<<"\n  "<<r.detail<<"\n\n";
 }
 const auto& s=sim.stats();
 std::cout<<"=== Summary ===\nSent: "<<s.sent<<"\nDelivered: "<<s.delivered<<"\nDropped: "<<s.dropped
 <<"\nUnroutable: "<<s.unroutable<<"\nTTL expired: "<<s.ttl_expired
 <<"\nDelivery ratio: "<<std::setprecision(1)<<s.delivery_ratio()<<"%\nAverage delivered latency: "
 <<std::setprecision(2)<<s.average_latency_ms()<<" ms\n";
}

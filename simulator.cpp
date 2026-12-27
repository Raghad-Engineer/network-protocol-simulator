#include "nps/simulator.hpp"
#include <random>
#include <utility>
namespace nps {
double SimulationStats::delivery_ratio() const noexcept { return sent?100.0*static_cast<double>(delivered)/static_cast<double>(sent):0.0; }
double SimulationStats::average_latency_ms() const noexcept { return delivered?total_latency_ms/static_cast<double>(delivered):0.0; }
Simulator::Simulator(Network network,std::uint32_t seed):network_(std::move(network)),random_(seed){}
bool Simulator::link_drops(double p) { if(p<=0)return false; if(p>=1)return true; return std::bernoulli_distribution(p)(random_); }
PacketResult Simulator::transmit(const Packet& packet) {
 ++stats_.sent;
 if(packet.payload_bytes==0) { ++stats_.dropped; return {packet.id,PacketStatus::Dropped,{},0,"Payload must contain at least one byte."}; }
 if(!network_.has_node(packet.source)||!network_.has_node(packet.destination)) { ++stats_.unroutable; return {packet.id,PacketStatus::NoRoute,{},0,"Source or destination node does not exist."}; }
 auto route=network_.shortest_path(packet.source,packet.destination);
 if(!route) { ++stats_.unroutable; return {packet.id,PacketStatus::NoRoute,{},0,"No enabled route connects source and destination."}; }
 if(packet.source==packet.destination) { ++stats_.delivered; return {packet.id,PacketStatus::Delivered,route->nodes,0,"Source and destination are the same node."}; }
 if(packet.ttl==0||route->nodes.size()-1>packet.ttl) { ++stats_.ttl_expired; return {packet.id,PacketStatus::TtlExpired,route->nodes,0,"Packet TTL is insufficient for the selected route."}; }
 double latency=0;
 for(std::size_t i=0;i+1<route->nodes.size();++i) {
  bool found=false;
  for(const auto& edge:network_.neighbors(route->nodes[i])) if(edge.destination==route->nodes[i+1]&&edge.enabled) {
   found=true; latency+=edge.latency_ms;
   if(link_drops(edge.loss_probability)) { ++stats_.dropped; return {packet.id,PacketStatus::Dropped,route->nodes,latency,"Packet lost on link "+route->nodes[i]+" -> "+route->nodes[i+1]+"."}; }
   break;
  }
  if(!found) { ++stats_.unroutable; return {packet.id,PacketStatus::NoRoute,route->nodes,latency,"A selected link became unavailable."}; }
 }
 ++stats_.delivered; stats_.total_latency_ms+=latency;
 return {packet.id,PacketStatus::Delivered,route->nodes,latency,"Packet delivered successfully."};
}
const SimulationStats& Simulator::stats() const noexcept{return stats_;}
const Network& Simulator::network() const noexcept{return network_;}
std::string to_string(PacketStatus s) {
 switch(s){case PacketStatus::Delivered:return "DELIVERED";case PacketStatus::NoRoute:return "NO_ROUTE";case PacketStatus::Dropped:return "DROPPED";case PacketStatus::TtlExpired:return "TTL_EXPIRED";}
 return "UNKNOWN";
}
}

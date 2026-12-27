#include "nps/network.hpp"
#include <algorithm>
#include <cmath>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
namespace nps {
void Network::add_node(const NodeId& id) {
 if (id.empty()) throw std::invalid_argument("Node ID cannot be empty.");
 adjacency_.try_emplace(id);
}
void Network::add_link(const NodeId& from,const NodeId& to,double latency,double loss,bool bidirectional) {
 if(from==to) throw std::invalid_argument("Self-links are not supported.");
 if(!std::isfinite(latency)||latency<0) throw std::invalid_argument("Latency must be finite and non-negative.");
 if(!std::isfinite(loss)||loss<0||loss>1) throw std::invalid_argument("Loss probability must be between 0 and 1.");
 add_node(from); add_node(to);
 auto upsert=[](auto& links,const NodeId& dest,double ms,double probability) {
  auto it=std::find_if(links.begin(),links.end(),[&](const Link& l){return l.destination==dest;});
  if(it==links.end()) links.push_back({dest,ms,probability,true});
  else *it={dest,ms,probability,true};
 };
 upsert(adjacency_.at(from),to,latency,loss);
 if(bidirectional) upsert(adjacency_.at(to),from,latency,loss);
}
void Network::set_link_enabled(const NodeId& from,const NodeId& to,bool enabled) {
 auto n=adjacency_.find(from);
 if(n==adjacency_.end()) throw std::out_of_range("Unknown source node: "+from);
 auto l=std::find_if(n->second.begin(),n->second.end(),[&](const Link& x){return x.destination==to;});
 if(l==n->second.end()) throw std::out_of_range("Link does not exist: "+from+" -> "+to);
 l->enabled=enabled;
}
bool Network::has_node(const NodeId& id) const { return adjacency_.contains(id); }
const std::vector<Link>& Network::neighbors(const NodeId& id) const {
 auto it=adjacency_.find(id); if(it==adjacency_.end()) throw std::out_of_range("Unknown node: "+id); return it->second;
}
std::optional<Route> Network::shortest_path(const NodeId& source,const NodeId& destination) const {
 if(!has_node(source)||!has_node(destination)) return std::nullopt;
 if(source==destination) return Route{{source},0.0};
 const double inf=std::numeric_limits<double>::infinity();
 std::unordered_map<NodeId,double> dist; std::unordered_map<NodeId,NodeId> prev;
 for(const auto& [id,links]:adjacency_) { (void)links; dist[id]=inf; }
 dist[source]=0;
 using Entry=std::pair<double,NodeId>;
 std::priority_queue<Entry,std::vector<Entry>,std::greater<>> q; q.push({0,source});
 while(!q.empty()) {
  auto [d,u]=q.top(); q.pop(); if(d>dist.at(u)) continue; if(u==destination) break;
  for(const auto& edge:adjacency_.at(u)) if(edge.enabled) {
   double candidate=d+edge.latency_ms;
   if(candidate<dist.at(edge.destination)) { dist[edge.destination]=candidate; prev[edge.destination]=u; q.push({candidate,edge.destination}); }
  }
 }
 if(!std::isfinite(dist.at(destination))) return std::nullopt;
 std::vector<NodeId> path; NodeId cursor=destination; path.push_back(cursor);
 while(cursor!=source) { auto it=prev.find(cursor); if(it==prev.end()) return std::nullopt; cursor=it->second; path.push_back(cursor); }
 std::reverse(path.begin(),path.end()); return Route{std::move(path),dist.at(destination)};
}
std::size_t Network::node_count() const noexcept { return adjacency_.size(); }
}

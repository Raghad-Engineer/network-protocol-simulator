#pragma once
#include <cstddef>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>
namespace nps {
using NodeId = std::string;
struct Link { NodeId destination; double latency_ms{}; double loss_probability{}; bool enabled{true}; };
struct Route { std::vector<NodeId> nodes; double total_latency_ms{}; };
class Network {
public:
 void add_node(const NodeId& id);
 void add_link(const NodeId& from, const NodeId& to, double latency_ms, double loss_probability=0.0, bool bidirectional=true);
 void set_link_enabled(const NodeId& from, const NodeId& to, bool enabled);
 [[nodiscard]] bool has_node(const NodeId& id) const;
 [[nodiscard]] const std::vector<Link>& neighbors(const NodeId& id) const;
 [[nodiscard]] std::optional<Route> shortest_path(const NodeId& source, const NodeId& destination) const;
 [[nodiscard]] std::size_t node_count() const noexcept;
private:
 std::unordered_map<NodeId, std::vector<Link>> adjacency_;
};
}

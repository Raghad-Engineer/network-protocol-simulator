#pragma once
#include "nps/network.hpp"
#include <cstddef>
#include <cstdint>
#include <random>
#include <string>
#include <vector>
namespace nps {
struct Packet { std::uint64_t id{}; NodeId source; NodeId destination; std::size_t payload_bytes{}; std::uint32_t ttl{16}; };
enum class PacketStatus { Delivered, NoRoute, Dropped, TtlExpired };
struct PacketResult { std::uint64_t packet_id{}; PacketStatus status{PacketStatus::NoRoute}; std::vector<NodeId> path; double latency_ms{}; std::string detail; };
struct SimulationStats {
 std::size_t sent{}, delivered{}, dropped{}, unroutable{}, ttl_expired{};
 double total_latency_ms{};
 [[nodiscard]] double delivery_ratio() const noexcept;
 [[nodiscard]] double average_latency_ms() const noexcept;
};
class Simulator {
public:
 explicit Simulator(Network network, std::uint32_t seed=42);
 [[nodiscard]] PacketResult transmit(const Packet& packet);
 [[nodiscard]] const SimulationStats& stats() const noexcept;
 [[nodiscard]] const Network& network() const noexcept;
private:
 Network network_; std::mt19937 random_; SimulationStats stats_;
 [[nodiscard]] bool link_drops(double probability);
};
[[nodiscard]] std::string to_string(PacketStatus status);
}

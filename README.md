# Network Protocol Simulator

A C++20 project that models a routed computer network, selects latency-aware paths, forwards packets hop by hop, simulates link loss, and reports delivery metrics.

> Scope: an educational packet-forwarding simulator. It does not implement a real TCP/IP stack or send traffic through physical network interfaces.

## Highlights

- Weighted graph topology with routers and end hosts.
- Dijkstra shortest-path routing using link latency as edge weight.
- Packet forwarding with configurable payload size and TTL.
- Per-link packet loss probability from 0.0 to 1.0.
- Link enable/disable controls for failure scenarios.
- Metrics: delivery ratio, average delivered latency, delivered, dropped, unroutable, and TTL-expired packets.
- Seeded random generator for repeatable loss experiments.
- Dependency-free automated tests using CTest.

## Architecture

```text
include/nps/
  network.hpp       Network graph and route API
  simulator.hpp     Packet, result, simulator, and metrics API
src/
  network.cpp       Graph operations and Dijkstra
  simulator.cpp     Packet forwarding and statistics
  main.cpp          Demonstration scenario
tests/
  test_main.cpp     Unit tests
```

## Requirements

- CMake 3.20+
- C++20 compiler (GCC 10+, Clang 12+, or recent Visual Studio 2022 toolset)
- No external libraries

## Build

Linux / macOS:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

Windows PowerShell:

```powershell
cmake -S . -B build
cmake --build build --config Release
```

## Run

Linux / macOS:

```bash
./build/npsim
```

Windows:

```powershell
.\build\Release\npsim.exe
```

The demo builds two alternative routes between `PC-A` and `PC-B`, transmits ten packets, and prints each result plus a summary.

## Test

```bash
ctest --test-dir build --output-on-failure
```

The tests cover Dijkstra route selection, disabled links, successful delivery, deterministic 100% packet loss, TTL expiration, and invalid latency.

## Core model

Each link stores:
- `latency_ms`: non-negative edge weight used by Dijkstra.
- `loss_probability`: probability that a packet is lost while traversing this link.
- `enabled`: whether the link participates in routing.

For every packet, the simulator validates its fields, computes the lowest-latency path, checks TTL against hop count, then evaluates each traversed link's loss probability.

## Metrics

| Metric | Definition |
|---|---|
| Delivery ratio | `delivered / sent * 100` |
| Average latency | Mean latency of successfully delivered packets |
| Dropped | Packet lost on a link or rejected for an empty payload |
| Unroutable | Unknown endpoint or no enabled route |
| TTL expired | TTL cannot cover the selected route's hop count |

Partial latency for a dropped packet is returned in its `PacketResult`, but only delivered packets contribute to average latency.

## Example API

```cpp
nps::Network network;
network.add_link("Host-A", "Router-1", 2.0, 0.01);
network.add_link("Router-1", "Host-B", 4.0, 0.00);

nps::Simulator simulator(std::move(network), 123);
const nps::Packet packet{1, "Host-A", "Host-B", 1024, 8};
const auto result = simulator.transmit(packet);
```

## Current limitations

This version uses an in-memory topology, fixed per-link latency, independent per-link loss, one shortest-latency route, and a single-threaded simulation loop. It does not yet model bandwidth, queueing, congestion control, packet serialization time, or real socket communication.

## Future extensions

- Load topologies from JSON.
- Add bandwidth and serialization delay.
- Model queues and congestion.
- Compare link-state and distance-vector routing.
- Export metrics to CSV.
- Add CLI options for topology and traffic scenarios.

## License

MIT. Review the included `LICENSE` file before publishing.

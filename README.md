# Embedded AI for Network Devices — Prototype

Personal R&D project exploring the building blocks of an embedded AI pipeline
for network security devices (routers, firewalls, edge devices).

## Project Structure

| Module | Language | Description |
|---|---|---|
| `circular_buffer` | C | Lock-free ring buffer — embedded time-series store |
| `graph_analytics` | C++ / Python | Graph analytics module — lateral movement detection |
| `onnx_hello` | C++ | ONNX Runtime 1.25.1 integration on CPU |

## Stack

- OS : Ubuntu 24.04 (WSL2)
- Compiler : g++ 13.3 / gcc 13.3
- Build : CMake 3.28
- Libraries : Boost.Graph 1.83, ONNX Runtime 1.25.1, NetworkX 3.6
- Database : PostgreSQL 18 + TimescaleDB 2.26.4
- Profiling : Valgrind Massif 3.22

## Context

These prototypes demonstrate hands-on understanding of the core components
described in an Embedded AI Software Engineer role:
time-series databases, graph analytics modules, and AI inference engines
running under embedded hardware constraints (no GPU, limited RAM, microsecond latency).

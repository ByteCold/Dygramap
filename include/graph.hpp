#pragma once
#include <cstdint>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <limits>

using NodeId = std::uint32_t;
using Dist = std::uint64_t;

constexpr NodeId NO_NODE = std::numeric_limits<NodeId>::max();
constexpr Dist INF = std::numeric_limits<Dist>::max();

struct Arc {
  NodeId to;
  Dist w;
  NodeId mid; // node skipped by a shortcut
};

using Adjacency = std::vector<std::vector<Arc>>;

struct Graph {
  Adjacency out;
  NodeId size() const {return static_cast<NodeId>(out.size()); }
};

//"n m" on the first line, then m lines  "u v w" (directed, 0-indexed)

inline Graph load_graph(const std::string path) {
  std::ifstream in(path);
  if(!in) throw std::runtime_error("cannot open" + path);

  long long n{}, m{};
  if(!(in >> n >> m) || m < 0 || n >= NO_NODE)
    throw std::runtime_error("bad header, expected: n,m");

  Graph g;
  g.out.resize(static_cast<std::size_t>(n));
  for(long long i = 0; i < m; ++i) {
    long long u{},v{},w{};
    if (!(in >> u >> v >> w))
      throw std::runtime_error("edge list ends early");
    if (u < 0 || u >= n || v < 0 || v >= n || w < 0)
      throw std::runtime_error("bad edge on line" + std::to_string(i+2));
    g.out[u].push_back({static_cast<NodeId>(v), static_cast<Dist>(w), NO_NODE});
  }

  return g;
}

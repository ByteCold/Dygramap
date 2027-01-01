#pragma once
#include <algorithm>
#include <cstddef>
#include <functional>
#include <queue>
#include <utility>

#include "graph.hpp"

struct Route {
  Dist dist = INF;
  std::vector<NodeId> path; // empty if unreachable
  std::size_t settled = 0; 
};

using MinQueue = std::priority_queue<std::pair<Dist, NodeId>,
                                     std::vector<std::pair<Dist, NodeId>>,
                                     std::greater<std::pair<Dist, NodeId>>>;

struct Search {
  std::vector<Dist> dist;
  std::vector<NodeId> parent;
  std::vector<NodeId> touched;
  MinQueue queue;

  explicit Search(NodeId n) : dist(n, INF), parent(n, NO_NODE) {}

  void reset() {
    for(NodeId v: touched) {
      dist[v] = INF;
      parent[v] = NO_NODE;

    }

    touched.clear();
    queue = MinQueue();
  }

  void relax(NodeId v, Dist d, NodeId from) {
    if (d >= dist[v]) return;
    if (dist[v] == INF) touched.push_back(v);
    dist[v] = d;
    parent[v] = from;
    queue.push({d, v});
  }
};


class Dijkstra {
  public:
    explicit Dijkstra(const Graph& g): g_(g), s_(g.size()) {}

    Route query(NodeId source, NodeId target) {
      s_.reset();
      s_.relax(source, 0, NO_NODE);
      Route r;
      while(!s_.queue.empty()) {
        auto [d,u] = s_.queue.top();
        s_.queue.pop();
        if (d > s_.dist[u]) continue;
        ++r.settled;
        if (u == target) break;
        for(const Arc& a: g_.out[u]) 
          s_.relax(a.to, d + a.w, u);
      }

      r.dist = s_.dist[target];
      if (r.dist == INF) return r;
      for(NodeId v = target; v != NO_NODE; v = s_.parent[v])
        r.path.push_back(v);
      std::reverse(r.path.begin(), r.path.end());
      return r;
    }

  private:
    const Graph& g_;
    Search s_;
};



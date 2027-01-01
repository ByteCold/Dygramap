#pragma once
#include <unordered_map>

#include "dijkstra.hpp"

class ContractionHierarchy {
  private:
    struct Edge {
      Dist w{};
      NodeId mid{};
    };

    using Overlay = std:: vector<std::unordered_map<NodeId, Edge>>;

    struct Shortcut {
      NodeId from{}, to{};
      Dist w{};
    };

    std::vector<Shortcut> find_shortcut(NodeId v);
    void witness_search(NodeId source, NodeId skip, Dist limit);
    void unpack(NodeId from, NodeId to, std::vector<NodeId>& path) const;
    NodeId middle(NodeId from, NodeId to) const;

    NodeId m_n;
    std::vector<NodeId> m_rank;
    Adjacency m_up;
    Adjacency m_down;
    Overlay m_out, m_in;
    Search m_fwd, m_bwd;
    std::size_t m_shortcuts = 0;
  public:
    explicit ContractionHierarchy(const Graph& g);
    Route query(NodeId source, NodeId target);
    std::size_t shortcut_count() const {return m_shortcuts;}
};

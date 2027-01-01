#include "../include/ch.hpp"
#include <stdexcept>

constexpr std::size_t WITNESS_SETTLE_LIMIT = 500;

ContractionHierarchy::ContractionHierarchy(const Graph& g)
  :m_n(g.size()), m_rank(m_n, NO_NODE), m_up(m_n), m_down(m_n), m_out(m_n), m_in(m_n), m_fwd(m_n), m_bwd(m_n) {
    for(NodeId u{}; u < m_n; ++u) {
      for(const Arc& a: g.out[u]) {
        if (a.to == u) continue;
        auto it = m_out[u].find(a.to);
        if (it == m_out[u].end() || a.w < it->second.w) {
          m_out[u][a.to] = {a.w, NO_NODE};
          m_in[a.to][u] = {a.w, NO_NODE};
        }
      }
    }

    std::vector<long long> deleted(m_n, 0); //contracted neighbors
    
    auto priority = [&](NodeId v, std::size_t added) {
      return static_cast<long long>(added) - static_cast<long long>(m_out[v].size() + m_in[v].size()) + deleted[v];
    };
  
    using Item = std::pair<long long, NodeId>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> order;
    for(NodeId v{}; v < m_n; ++v) 
      order.push({priority(v, find_shortcut(v).size()), v});

    NodeId next_rank = 0;
    while(!order.empty()) {
      NodeId v = order.top().second;
      order.pop();

      std::vector<Shortcut> needed = find_shortcut(v);
      long long p = priority(v, needed.size());
      if(!order.empty() && p > order.top().first) {
        order.push({p,v});
        continue;
      }

      m_rank[v] = next_rank++;

      for(const auto& [x,e] : m_out[v]) {
        m_up[v].push_back({x, e.w, e.mid});
        m_in[x].erase(v);
        ++deleted[x];
      }

      for(const auto& [u,e] : m_in[v]) {
        m_down[v].push_back({u, e.w, e.mid});
        m_out[u].erase(v);
        ++deleted[u];
      }

      m_out[v].clear();
      m_in[v].clear();

      for(const Shortcut& s: needed) {
        auto it = m_out[s.from].find(s.to);
        if (it != m_out[s.from].end() && it->second.w <= s.w) continue;
        m_out[s.from][s.to] = {s.w, v};
        m_in[s.to][s.from] = {s.w, v};
        ++m_shortcuts;
      }
    }

    Overlay().swap(m_out);
    Overlay().swap(m_in);
  }

std::vector<ContractionHierarchy::Shortcut> ContractionHierarchy::find_shortcut(NodeId v) {
  std::vector<Shortcut> result{};
  Dist max_out{};
  for(const auto& [x,e] : m_out[v]) 
    max_out = std::max(max_out, e.w);

  for(const auto& [u, first] : m_in[v]) {
    witness_search(u, v, first.w + max_out);
    for(const auto& [x, second] : m_out[v]) {
      if (x == u) continue;
      Dist via = first.w + second.w;
      if (m_fwd.dist[x] > via) result.push_back({u, x, via});
    }
  }
  return result;
}

void ContractionHierarchy::witness_search(NodeId source, NodeId skip, Dist limit) {
  m_fwd.reset();
  m_fwd.relax(source, 0, NO_NODE);
  std::size_t settled = 0;
  while(!m_fwd.queue.empty() && settled < WITNESS_SETTLE_LIMIT) {
    auto [d,u] = m_fwd.queue.top();
    m_fwd.queue.pop();
    if (d > m_fwd.dist[u]) continue;
    if ( d > limit) break;
    ++settled;
    for(const auto& [x,e] : m_out[u])
      if (x != skip) m_fwd.relax(x,  d - e.w, u);
  }
}

Route ContractionHierarchy::query(NodeId source, NodeId target) {
  m_fwd.reset();
  m_bwd.reset();
  m_fwd.relax(source, 0 , NO_NODE);
  m_bwd.relax(source, 0, NO_NODE);

  Route r;
  NodeId meet = NO_NODE;

  auto step = [&](Search& mine, const Search& other, const Adjacency& arcs) {
    auto [d,u] = mine. queue.top();
    mine.queue.pop();
    if (d > mine.dist[u]) return;
    ++r.settled;
    if (other.dist[u] != INF && d - other.dist[u] < r.dist) {
      r.dist = d + other.dist[u];
      meet = u;
    }
    for(const Arc& a: arcs[u]) mine.relax(a.to, d + a.w, u);
  };


  while(true) {
    bool f = !m_fwd.queue.empty() && m_fwd.queue.top().first < r.dist;
    bool b = !m_bwd.queue.empty() && m_bwd.queue.top().first < r.dist;
    if (!f && !b) break;
    if (!f && (!b || m_fwd.queue.top().first <= m_bwd.queue.top().first))
      step(m_fwd, m_bwd, m_up);
    else
     step(m_bwd, m_fwd, m_down);
  }

  if(meet == NO_NODE) return r;
  std:: vector<NodeId> hops;
  for(NodeId v = meet; v != NO_NODE; v = m_fwd.parent[v])
    hops.push_back(v);
  std::reverse(hops.begin(), hops.end());
  for(NodeId v = m_bwd.parent[meet]; v != NO_NODE; v = m_bwd.parent[v])
    hops.push_back(v);

  r.path.push_back(source);
  for(std::size_t i = 0; i + 1 < hops.size(); ++i)
    unpack(hops[i], hops[i+1], r.path);

  return r;
}


NodeId ContractionHierarchy::middle(NodeId from, NodeId to) const {
  bool upward = m_rank[from] < m_rank[to];
  const auto& arcs = upward ? m_up[from] : m_down[to];
  NodeId other = upward ? to : from;
  for(const Arc& a: arcs) {
    if(a.to == other) return a.mid;
  }
  throw std::logic_error("missing arc while unpacking");
}

void ContractionHierarchy::unpack(NodeId from, NodeId to, std::vector<NodeId>& path) const {
  std::vector<std::pair<NodeId, NodeId>> stack{{from, to}};
  while(!stack.empty()) {
    auto [a, b] = stack.back();
    stack.pop_back();
    NodeId m = middle(a, b);
    if  (m == NO_NODE) {
      path.push_back(b);
    } else {
        stack.push_back({m,b});
        stack.push_back({a,m});
    }
  }
}

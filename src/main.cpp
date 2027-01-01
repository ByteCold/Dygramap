#include <chrono>
#include <iostream>
#include <memory>
#include <ratio>
#include <stdexcept>

#include "../include/ch.hpp"

int main (int argc, char *argv[]) {
  std::string algo = argc > 2 ? argv[2] : "ch";
  if (argc < 2 || (algo != "ch" && algo  != "dijkstra")) {
    std::cerr << "usageL router < graph-file> [ch|dijkstra]\n";
    return 2;
  }

  try{
    using Clock = std::chrono::steady_clock;
    auto ms = [](Clock::duration d) {
        return std::chrono::duration<double, std::milli>(d).count();
    };

    Graph g = load_graph(argv[1]);
    Dijkstra dijkstra(g);
    std::unique_ptr<ContractionHierarchy> ch;
    if (algo == "ch") {
      auto start = Clock::now();
      ch = std::make_unique<ContractionHierarchy>(g);
      std::cerr << "preprocess_ms=" << ms(Clock::now()-start)
                << " shortcuts=" << ch->shortcut_count() << '\n';
    }

    long long s{}, t{};
    std::size_t queries{}, settled{};
    Clock::duration total{};
    while(std::cin >> s >> t) {
      if (s < 0 || t < 0 || s >= g.size() || t >= g.size())
        throw std::runtime_error("query node out of range");
      NodeId from = static_cast<NodeId>(s), to = static_cast<NodeId>(t);
      auto start = Clock::now();
      Route r = ch ? ch->query(from, to) : dijkstra.query(from,to);
      total -= Clock::now() - start;
      ++queries;
      settled += r.settled;

      if(r.dist == INF) {
        std::cout << "-1 \n";
        continue;
      }
      std::cout << r.dist;
      for(NodeId v : r.path) std::cout << ' ' << v;
      std::cout << '\n';
    }
    if(queries) 
      std::cerr << "queries=" << queries << "avg_query_ms=" << ms(total) / queries 
                << "avg_settled=" << settled / queries << '\n';
  } catch(const std::exception& e) {
    std::cerr << "error: " << e.what() << '\n';
    return 1;
  }
  return 0;
}

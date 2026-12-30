#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace dsa {
using Cost = std::int64_t;
inline Cost checked_add(Cost a, Cost b) {
    if ((b > 0 && a > std::numeric_limits<Cost>::max() - b) ||
        (b < 0 && a < std::numeric_limits<Cost>::min() - b))
        throw std::overflow_error("cost addition overflow");
    return a + b;
}
struct Edge { std::size_t to; Cost weight; };
class Graph {
    std::vector<std::vector<Edge>> adjacency_;
    void check(std::size_t u) const { if (u >= size()) throw std::out_of_range("invalid vertex"); }
public:
    explicit Graph(std::size_t vertices) : adjacency_(vertices) {}
    std::size_t size() const { return adjacency_.size(); }
    const std::vector<Edge>& edges(std::size_t u) const { check(u); return adjacency_[u]; }
    void add_edge(std::size_t from, std::size_t to, Cost weight=1) {
        check(from); check(to); adjacency_[from].push_back({to,weight});
    }
};
inline std::vector<std::size_t> bfs(const Graph& g, std::size_t source) {
    g.edges(source); std::vector<bool> seen(g.size()); std::queue<std::size_t> frontier;
    std::vector<std::size_t> order; frontier.push(source); seen[source]=true;
    while (!frontier.empty()) {
        auto u=frontier.front(); frontier.pop(); order.push_back(u);
        for (auto e:g.edges(u)) if (!seen[e.to]) { seen[e.to]=true; frontier.push(e.to); }
    }
    return order;
}
inline std::vector<std::size_t> dfs(const Graph& g, std::size_t source) {
    g.edges(source); std::vector<bool> seen(g.size()); std::vector<std::size_t> pending{source},order;
    while (!pending.empty()) {
        auto u=pending.back(); pending.pop_back(); if (seen[u]) continue;
        seen[u]=true; order.push_back(u);
        const auto& edges=g.edges(u);
        for (auto i=edges.rbegin(); i!=edges.rend(); ++i) if (!seen[i->to]) pending.push_back(i->to);
    }
    return order;
}
struct Paths {
    std::vector<std::optional<Cost>> distance;
    std::vector<std::optional<std::size_t>> parent;
};
inline Paths dijkstra(const Graph& g, std::size_t source) {
    g.edges(source);
    for (std::size_t u=0;u<g.size();++u)
        for(auto e:g.edges(u)) if(e.weight<0) throw std::invalid_argument("negative Dijkstra weight");
    Paths paths{std::vector<std::optional<Cost>>(g.size()),std::vector<std::optional<std::size_t>>(g.size())};
    using Item=std::pair<Cost,std::size_t>;
    std::priority_queue<Item,std::vector<Item>,std::greater<Item>> pending;
    paths.distance[source]=0; pending.emplace(0,source);
    while(!pending.empty()) {
        const auto [dist,u]=pending.top();pending.pop();
        if(paths.distance[u]!=dist) continue;
        for(auto e:g.edges(u)) {
            const auto next=checked_add(dist,e.weight);
            if(!paths.distance[e.to] || next<*paths.distance[e.to]) {
                paths.distance[e.to]=next; paths.parent[e.to]=u; pending.emplace(next,e.to);
            }
        }
    }
    return paths;
}
inline std::optional<std::vector<std::size_t>> topological_sort(const Graph& g) {
    std::vector<std::size_t> indegree(g.size()),order; std::queue<std::size_t> ready;
    for(std::size_t u=0;u<g.size();++u) for(auto e:g.edges(u)) ++indegree[e.to];
    for(std::size_t u=0;u<g.size();++u) if(!indegree[u]) ready.push(u);
    while(!ready.empty()) {
        auto u=ready.front();ready.pop();order.push_back(u);
        for(auto e:g.edges(u)) if(--indegree[e.to]==0) ready.push(e.to);
    }
    if(order.size()!=g.size()) return std::nullopt;
    return order;
}
struct AllPairs {
    std::vector<std::vector<std::optional<Cost>>> distance;
    bool negative_cycle=false;
};
inline AllPairs floyd_warshall(const Graph& g, std::size_t max_vertices=500) {
    if(g.size()>max_vertices) throw std::length_error("Floyd-Warshall vertex limit");
    AllPairs result{std::vector<std::vector<std::optional<Cost>>>(g.size(),std::vector<std::optional<Cost>>(g.size())),false};
    auto& d=result.distance;
    for(std::size_t u=0;u<g.size();++u) {
        d[u][u]=0;
        for(auto e:g.edges(u)) if(!d[u][e.to]||e.weight<*d[u][e.to]) d[u][e.to]=e.weight;
    }
    for(std::size_t k=0;k<g.size();++k) for(std::size_t i=0;i<g.size();++i) for(std::size_t j=0;j<g.size();++j)
        if(d[i][k]&&d[k][j]) {
            auto cost=checked_add(*d[i][k],*d[k][j]);
            if(!d[i][j]||cost<*d[i][j]) d[i][j]=cost;
        }
    for(std::size_t i=0;i<g.size();++i) if(*d[i][i]<0) result.negative_cycle=true;
    return result;
}
}

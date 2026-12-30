#include "dsa/sorting.hpp"
#include "dsa/structures.hpp"
#include "dsa/graphs.hpp"
#include "dsa/dynamic.hpp"
#include "dsa/greedy.hpp"
#include <iostream>
int main() {
    dsa::Array data{6,3,1,7,3,-5};
    dsa::quick_sort(data);
    std::cout<<"Sorted:";for(auto x:data)std::cout<<' '<<x;std::cout<<'\n';
    auto index=dsa::binary_search(data,3);
    if(index)std::cout<<"First 3 at index "<<*index<<'\n';
    dsa::Graph graph(5);
    graph.add_edge(0,1,4);graph.add_edge(0,2,1);graph.add_edge(2,1,2);graph.add_edge(1,3,1);
    auto paths=dsa::dijkstra(graph,0);
    std::cout<<"Distances:";
    for(auto v:paths.distance)if(v)std::cout<<' '<<*v;else std::cout<<" unreachable";
    std::cout<<"\nKnapsack maximum: "<<dsa::knapsack_01({10,20,30},{60,100,120},50)
             <<"\nLCS: "<<dsa::longest_common_subsequence("ABCBDAB","BDCABA")<<'\n';
    auto codes=dsa::huffman_codes({{'A',5},{'B',2},{'C',1}});
    for(const auto& [symbol,code]:codes)std::cout<<symbol<<": "<<code<<'\n';
}

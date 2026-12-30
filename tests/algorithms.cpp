#include "dsa/graphs.hpp"
#include "dsa/dynamic.hpp"
#include "dsa/greedy.hpp"
#include "dsa/matrix.hpp"
#include "test_support.hpp"
#include <numeric>
#include <random>
int main() {
    using namespace dsa;
    using Vertices=std::vector<std::size_t>;
    Graph g(6);g.add_edge(0,1,4);g.add_edge(0,2,0);g.add_edge(2,1,1);g.add_edge(1,3,2);g.add_edge(2,3,9);g.add_edge(3,4,3);
    require(bfs(g,0)==Vertices({0,1,2,3,4}),"BFS order and disconnected vertex");
    require(dfs(g,0)==Vertices({0,1,3,4,2}),"DFS order");
    auto path=dijkstra(g,0);
    require(path.distance[0]==0&&path.distance[1]==1&&path.distance[2]==0&&path.distance[3]==3&&path.distance[4]==6&&!path.distance[5],"Dijkstra zero edge and unreachable");
    require(path.parent[1]==2&&path.parent[3]==1,"predecessors");
    auto order=topological_sort(g);require(order.has_value()&&order->size()==6,"topological order");
    Vertices pos(6);for(std::size_t i=0;i<order->size();++i) pos[(*order)[i]]=i;
    for(std::size_t u=0;u<g.size();++u)for(auto e:g.edges(u))require(pos[u]<pos[e.to],"topological edge precedence");
    auto all=floyd_warshall(g);require(!all.negative_cycle&&all.distance[0]==path.distance,"all-pairs agrees with Dijkstra");
    g.add_edge(4,0);require(!topological_sort(g),"cycle rejected");
    Graph neg(3);neg.add_edge(0,1,-2);neg.add_edge(1,2,3);
    rejects<std::invalid_argument>([&]{dijkstra(neg,0);},"Dijkstra negative edge");
    require(floyd_warshall(neg).distance[0][2]==1,"negative edge allowed in Floyd");
    neg.add_edge(2,0,-2);require(floyd_warshall(neg).negative_cycle,"negative cycle flag");
    rejects<std::out_of_range>([&]{bfs(g,6);},"invalid source");
    rejects<std::out_of_range>([&]{g.add_edge(0,6);},"invalid target");
    rejects<std::length_error>([&]{floyd_warshall(g,2);},"all pairs memory cap");
    Graph overflow(3);overflow.add_edge(0,1,std::numeric_limits<Cost>::max());overflow.add_edge(1,2,1);
    rejects<std::overflow_error>([&]{dijkstra(overflow,0);},"cost overflow");
    Graph empty(0);require(topological_sort(empty)->empty(),"empty DAG");
    // Deterministic random small graphs: compare independent shortest path algorithms.
    std::mt19937 rng(123);
    for(int trial=0;trial<50;++trial) {
        Graph random(8);
        for(std::size_t u=0;u<8;++u)for(std::size_t v=0;v<8;++v)
            if(u!=v&&rng()%4==0)random.add_edge(u,v,static_cast<Cost>(rng()%20));
        auto reference=floyd_warshall(random);
        for(std::size_t source=0;source<8;++source)require(dijkstra(random,source).distance==reference.distance[source],"random shortest path cross-check");
    }
    require(fibonacci(0)==0&&fibonacci(1)==1&&fibonacci(10)==55,"Fibonacci base and recurrence");
    require(fibonacci(93)==12200160415121876738ULL,"Fibonacci max representable");
    rejects<std::overflow_error>([]{fibonacci(94);},"Fibonacci overflow");
    require(knapsack_01({10,20,30},{60,100,120},50)==220,"0/1 knapsack example");
    require(knapsack_01({2},{5},6)==5,"no repeated item");
    require(knapsack_01({1},{7},0)==0&&knapsack_01({}, {},3)==0,"empty/zero knapsack");
    rejects<std::invalid_argument>([]{knapsack_01({0},{3},2);},"invalid weight");
    rejects<std::invalid_argument>([]{knapsack_01({1},{},2);},"mismatched arrays");
    for(int trial=0;trial<60;++trial) {
        std::vector<int> w(6);std::vector<Cost> v(6);
        for(std::size_t i=0;i<w.size();++i){w[i]=1+static_cast<int>(rng()%8);v[i]=static_cast<Cost>(rng()%30);}
        std::size_t cap=rng()%20;Cost best=0;
        for(unsigned mask=0;mask<64;++mask){std::size_t weight=0;Cost value=0;
            for(std::size_t i=0;i<w.size();++i)if(mask&(1U<<i)){weight+=static_cast<std::size_t>(w[i]);value+=v[i];}
            if(weight<=cap)best=std::max(best,value);}
        require(knapsack_01(w,v,cap)==best,"knapsack brute-force comparison");
    }
    require(longest_common_subsequence("ABCBDAB","BDCABA").size()==4,"LCS length");
    require(longest_common_subsequence("ABC","AXC")=="AC"&&longest_common_subsequence("","ABC").empty(),"LCS reconstruction");
    require(matrix_chain_cost({10,30,5,60})==4500&&matrix_chain_cost({4,5})==0,"matrix chain optimal cost");
    rejects<std::invalid_argument>([]{matrix_chain_cost({1,0});},"matrix invalid dimension");
    rejects<std::overflow_error>([]{matrix_chain_cost({std::numeric_limits<Cost>::max(),3,5});},"matrix cost overflow");
    auto frac=fractional_knapsack({{10,60},{20,100},{30,120}},50);
    require(std::abs(frac.value-240.0)<1e-9&&frac.fractions[0]==1&&frac.fractions[1]==1,"fractional knapsack");
    require(fractional_knapsack({},10).value==0,"empty fractional knapsack");
    rejects<std::invalid_argument>([]{fractional_knapsack({{0,1}},1);},"zero-weight fractional item");
    auto sched=schedule_lpt({3,5,6,10,11,14,15,18,20},3);std::vector<Cost> assigned;
    for(std::size_t i=0;i<sched.loads.size();++i) {
        require(std::accumulate(sched.assignments[i].begin(),sched.assignments[i].end(),Cost{0})==sched.loads[i],"reported per-processor load");
        assigned.insert(assigned.end(),sched.assignments[i].begin(),sched.assignments[i].end());
    }
    std::sort(assigned.begin(),assigned.end());require(assigned==std::vector<Cost>({3,5,6,10,11,14,15,18,20}),"each job assigned once");
    rejects<std::invalid_argument>([]{schedule_lpt({1},0);},"zero processors");
    require(huffman_codes({}).empty(),"empty Huffman alphabet");
    require(huffman_codes({{0,5}}).at(0)=="0","single NUL symbol");
    const std::map<unsigned char,Cost> freq{{'A',22},{'B',12},{'C',24},{'D',6},{'E',27},{'F',9}};
    auto codes=huffman_codes(freq);require(codes.size()==freq.size()&&codes==huffman_codes(freq),"deterministic complete Huffman alphabet");
    Cost encoded_bits=0;for(auto [symbol,code]:codes){encoded_bits+=freq.at(symbol)*static_cast<Cost>(code.size());
        require(!code.empty(),"nonempty code");
        for(auto [other,other_code]:codes)if(symbol!=other)require(other_code.compare(0,code.size(),code)!=0,"prefix-free codes");}
    require(encoded_bits==242,"optimal Huffman merge cost");
    rejects<std::invalid_argument>([]{huffman_codes({{'a',0}});},"nonpositive frequency");
    require(transpose({{1,2,3},{4,5,6}})==Matrix({{1,4},{2,5},{3,6}}),"rectangular transpose");
    require(transpose({}).empty(),"empty transpose");
    rejects<std::invalid_argument>([]{transpose({{1,2},{3}});},"ragged matrix");
    std::cout << checks << " algorithm checks passed\n";
}

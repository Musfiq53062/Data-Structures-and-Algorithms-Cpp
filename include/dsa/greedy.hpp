#pragma once
#include "graphs.hpp"
#include <cmath>
#include <map>
#include <memory>
#include <tuple>
namespace dsa {
struct Item { double weight, value; };
struct FractionalResult { double value=0; std::vector<double> fractions; };
inline FractionalResult fractional_knapsack(const std::vector<Item>& items,double capacity) {
    if(!std::isfinite(capacity)||capacity<0) throw std::invalid_argument("invalid capacity");
    std::vector<std::size_t> order;
    for(std::size_t i=0;i<items.size();++i) {
        auto [w,v]=items[i];
        if(!std::isfinite(w)||!std::isfinite(v)||w<=0||v<0||!std::isfinite(v/w)) throw std::invalid_argument("invalid item");
        order.push_back(i);
    }
    std::stable_sort(order.begin(),order.end(),[&](auto a,auto b){return items[a].value/items[a].weight>items[b].value/items[b].weight;});
    FractionalResult result{0,std::vector<double>(items.size())};
    for(auto i:order) {
        if(capacity<=0) break;
        const double taken=std::min(capacity,items[i].weight);
        result.fractions[i]=taken/items[i].weight;result.value+=items[i].value*result.fractions[i];capacity-=taken;
        if(!std::isfinite(result.value)) throw std::overflow_error("fractional value overflow");
    }
    return result;
}
struct Schedule { std::vector<std::vector<Cost>> assignments;std::vector<Cost> loads; };
inline Schedule schedule_lpt(std::vector<Cost> jobs,std::size_t processors) {
    if(processors==0) throw std::invalid_argument("no processors");
    for(auto j:jobs) if(j<0) throw std::invalid_argument("negative duration");
    std::sort(jobs.rbegin(),jobs.rend());
    using Entry=std::pair<Cost,std::size_t>;
    std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry>> heap;
    Schedule out{std::vector<std::vector<Cost>>(processors),std::vector<Cost>(processors)};
    for(std::size_t i=0;i<processors;++i) heap.emplace(0,i);
    for(auto job:jobs) {
        auto [load,id]=heap.top();heap.pop();out.assignments[id].push_back(job);
        out.loads[id]=checked_add(load,job);heap.emplace(out.loads[id],id);
    }
    return out;
}
// Returns deterministic prefix codes; one symbol receives "0".
inline std::map<unsigned char,std::string> huffman_codes(const std::map<unsigned char,Cost>& frequencies) {
    struct Node { Cost freq;unsigned id;std::optional<unsigned char> symbol;std::shared_ptr<Node> left,right; };
    using Ptr=std::shared_ptr<Node>;
    auto later=[](const Ptr& a,const Ptr& b){return std::tie(a->freq,a->id)>std::tie(b->freq,b->id);};
    std::priority_queue<Ptr,std::vector<Ptr>,decltype(later)> heap(later);unsigned id=0;
    for(auto [symbol,freq]:frequencies) {
        if(freq<=0) throw std::invalid_argument("positive frequencies required");
        heap.push(std::make_shared<Node>(Node{freq,id++,symbol,nullptr,nullptr}));
    }
    if(heap.empty()) return {};
    while(heap.size()>1) {
        auto left=heap.top();heap.pop();auto right=heap.top();heap.pop();
        heap.push(std::make_shared<Node>(Node{checked_add(left->freq,right->freq),id++,std::nullopt,left,right}));
    }
    std::map<unsigned char,std::string> result;
    std::function<void(const Ptr&,std::string)> visit=[&](const Ptr& node,std::string prefix){
        if(node->symbol) {result[*node->symbol]=prefix.empty()?"0":prefix;return;}
        visit(node->left,prefix+"0");visit(node->right,prefix+"1");
    };
    visit(heap.top(),"");return result;
}
}

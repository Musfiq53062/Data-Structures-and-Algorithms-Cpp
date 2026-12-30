#pragma once
#include "graphs.hpp"
#include <algorithm>
#include <cstdint>
#include <limits>
#include <string>
#include <string_view>
#include <vector>
namespace dsa {
inline std::uint64_t fibonacci(unsigned n) {
    if(n>93) throw std::overflow_error("Fibonacci exceeds uint64");
    if(n==0) return 0;
    std::uint64_t a=0,b=1;
    for(unsigned i=1;i<n;++i) {const auto c=a+b;a=b;b=c;}
    return b;
}
inline Cost knapsack_01(const std::vector<int>& weights,const std::vector<Cost>& values,std::size_t capacity) {
    if(weights.size()!=values.size()) throw std::invalid_argument("weights/values size mismatch");
    if(capacity>1'000'000) throw std::length_error("knapsack capacity limit");
    std::vector<Cost> dp(capacity+1);
    for(std::size_t i=0;i<weights.size();++i) {
        if(weights[i]<=0||values[i]<0) throw std::invalid_argument("positive weights and nonnegative values required");
        const auto w=static_cast<std::size_t>(weights[i]);
        if(w>capacity) continue;
        for(auto c=capacity+1;c-- > w;) dp[c]=std::max(dp[c],checked_add(dp[c-w],values[i]));
    }
    return dp[capacity];
}
inline std::string longest_common_subsequence(std::string_view a,std::string_view b) {
    constexpr std::size_t max_cells=2'000'000;
    if(a.size()>=max_cells||b.size()>=max_cells||(a.size()+1)>max_cells/(b.size()+1))
        throw std::length_error("LCS table limit");
    std::vector<std::vector<std::size_t>> dp(a.size()+1,std::vector<std::size_t>(b.size()+1));
    for(std::size_t i=1;i<=a.size();++i) for(std::size_t j=1;j<=b.size();++j)
        dp[i][j]=a[i-1]==b[j-1]?dp[i-1][j-1]+1:std::max(dp[i-1][j],dp[i][j-1]);
    auto i=a.size(),j=b.size(); std::string out;
    while(i&&j) {
        if(a[i-1]==b[j-1]) {out+=a[--i];--j;}
        else if(dp[i-1][j]>=dp[i][j-1]) --i;
        else --j;
    }
    std::reverse(out.begin(),out.end());return out;
}
inline Cost checked_mul_nonnegative(Cost a,Cost b) {
    if(a<0||b<0) throw std::invalid_argument("negative dimension or cost");
    if(b && a>std::numeric_limits<Cost>::max()/b) throw std::overflow_error("multiplication overflow");
    return a*b;
}
inline Cost matrix_chain_cost(const std::vector<Cost>& dims) {
    if(dims.size()<2) throw std::invalid_argument("at least two dimensions");
    if(dims.size()>501) throw std::length_error("matrix chain limit");
    for(auto d:dims) if(d<=0) throw std::invalid_argument("positive matrix dimensions required");
    const auto n=dims.size()-1;
    std::vector<std::vector<Cost>> dp(n,std::vector<Cost>(n));
    for(std::size_t len=2;len<=n;++len) for(std::size_t i=0;i+len<=n;++i) {
        const auto j=i+len-1;std::optional<Cost> best;
        for(auto k=i;k<j;++k) {
            const auto cost=checked_add(checked_add(dp[i][k],dp[k+1][j]),checked_mul_nonnegative(checked_mul_nonnegative(dims[i],dims[k+1]),dims[j+1]));
            if(!best||cost<*best) best=cost;
        }
        dp[i][j]=*best;
    }
    return dp[0][n-1];
}
}

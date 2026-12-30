#pragma once
#include <stdexcept>
#include <vector>
namespace dsa {
using Matrix=std::vector<std::vector<int>>;
inline Matrix transpose(const Matrix& a) {
    if(a.empty()) return {};
    const auto cols=a.front().size();
    for(const auto& row:a) if(row.size()!=cols) throw std::invalid_argument("ragged matrix");
    Matrix out(cols,std::vector<int>(a.size()));
    for(std::size_t i=0;i<a.size();++i) for(std::size_t j=0;j<cols;++j) out[j][i]=a[i][j];
    return out;
}
}

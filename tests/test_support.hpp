#pragma once
#include <iostream>
#include <stdexcept>
#include <string>
inline int checks = 0;
inline void require(bool condition, const std::string& message) {
    ++checks;
    if (!condition) throw std::runtime_error(message);
}
template<class Exception, class Function>
void rejects(Function action, const std::string& message) {
    bool caught = false;
    try { action(); } catch (const Exception&) { caught = true; }
    require(caught, message);
}

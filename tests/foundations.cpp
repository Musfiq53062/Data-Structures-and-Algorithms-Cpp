#include "dsa/sorting.hpp"
#include "dsa/structures.hpp"
#include "test_support.hpp"
#include <array>
#include <limits>
#include <random>
int main() {
    using namespace dsa;
    using Sort = void(*)(Array&);
    const std::array<Sort,6> sorts{bubble_sort,insertion_sort,selection_sort,merge_sort,quick_sort,[](Array& a){counting_sort(a);}};
    std::mt19937 rng(42);
    for (auto sort : sorts) {
        for (const Array& input : {Array{},Array{1},Array{7,7,7},Array{-5,0,-5,2},Array{4,3,2,1},Array{1,2,3}}) {
            auto a=input, expected=input; std::sort(expected.begin(),expected.end()); sort(a); require(a==expected,"deterministic sorting case");
        }
        for (int n=0; n<75; ++n) {
            Array a(static_cast<std::size_t>(n)); for(auto& x:a) x=static_cast<int>(rng()%101)-50;
            auto expected=a; std::sort(expected.begin(),expected.end()); sort(a); require(a==expected,"randomized sort vs std::sort");
        }
    }
    require(!linear_search({}, 3),"empty linear search"); require(linear_search({7,7},7)==0,"linear first occurrence");
    require(!binary_search({},0),"empty binary search"); require(!binary_search({1,2,3},0),"binary miss");
    require(binary_search({1,2,2,3},2)==1,"first duplicate"); require(binary_search({1,2,3},3)==2,"last element");
    rejects<std::length_error>([]{Array a{std::numeric_limits<int>::min(),std::numeric_limits<int>::max()};counting_sort(a);},"bounded counting range");
    BoundedStack s(2); require(!s.pop(),"empty stack");require(s.push(1)&&s.push(2)&&!s.push(3),"stack capacity");
    require(s.peek()==2&&s.pop()==2&&s.pop()==1&&!s.pop(),"LIFO order"); BoundedStack zero(0);require(!zero.push(1),"zero capacity stack");
    CircularQueue q(2); require(!q.dequeue()&&q.enqueue(1)&&q.enqueue(2)&&!q.enqueue(3),"queue overflow");
    require(q.dequeue()==1&&q.enqueue(3)&&q.front()==2&&q.dequeue()==2&&q.dequeue()==3&&!q.dequeue(),"FIFO and wraparound");
    CircularQueue empty(0);require(!empty.enqueue(1)&&!empty.front(),"zero capacity queue");
    LinkedList l;require(!l.erase_first(1),"empty list");l.append(4);l.append(2);l.append(4);
    require(l.contains(2)&&!l.contains(7),"list search");require(l.erase_first(4)&&l.values()==Array({2,4}),"erase first only");
    require(l.erase_first(4)&&l.erase_first(2)&&l.values().empty(),"erase tail and head");
    BinarySearchTree tree;
    for(int x:{5,3,7,2,4,6,8})require(tree.insert(x),"insert unique BST key");
    require(!tree.insert(5)&&tree.contains(6)&&!tree.contains(9),"BST duplicate/miss");
    require(tree.inorder()==Array({2,3,4,5,6,7,8}),"inorder");
    require(tree.preorder()==Array({5,3,2,4,7,6,8}),"preorder");
    require(tree.postorder()==Array({2,4,3,6,8,7,5}),"postorder");
    require(tree.erase(5)&&tree.erase(2)&&!tree.erase(42),"two child, leaf and missing erase");
    require(tree.inorder()==Array({3,4,6,7,8}),"BST invariant");
    require(tree.erase(3)&&tree.inorder()==Array({4,6,7,8}),"erase one child");
    for(int x:{4,6,7,8})require(tree.erase(x),"erase remaining key");
    require(tree.inorder().empty(),"empty tree");
    std::cout << checks << " foundation checks passed\n";
}

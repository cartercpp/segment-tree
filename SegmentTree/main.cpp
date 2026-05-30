#include <iostream>
#include <iomanip>
#include "segment_tree.hpp"

int main()
{
	segment_tree<int> sTree{ 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
	std::cout << std::boolalpha << (sTree.query(0, 4) == 0 + 1 + 2 + 3);
}
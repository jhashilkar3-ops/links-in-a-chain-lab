#include <iostream>
#include "src/link.hpp"
#include "src/hello.hpp"


int main() {
  Link gold("Gold");
  Link silver("Silver");
  Link bronze("Bronze");
  Link iron("Iron");

  LinkedList chain;
  chain.append(&gold);
  chain.append(&silver);
  chain.append(&bronze);
  chain.append(&iron);

  std::cout << "=== Chain of Links (HEAD -> end) ===\n";
  chain.traverse();

  std::cout << "\nTotal links in chain : " << chain.get_size() << "\n";
  std::cout << "Material at index 2  : " << chain.get_material_at(2) << "\n";

  return 0;
}
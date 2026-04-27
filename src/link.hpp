#ifndef LINK_HPP
#define LINK_HPP

#include <string>

class Link {
private:
  std::string material;

public:
  explicit Link(std::string material);
  std::string get_material() const;
};

#endif // LINK_HPP
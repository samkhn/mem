#include "slab.h"

#include <iostream>

struct Point {
  int x;
  int y;
};

void print_point(Point *p) {
  if (!p) {
    std::cout << "nullptr";
  } else {
    std::cout << "{" << p->x << ", " << p->y << "}";
  }
}

auto main() -> int {
  static unsigned char buffer[1024];
  auto pool = SlabAllocator::Create(&buffer, sizeof(buffer), sizeof(Point));
  if (!pool) {
    std::cerr << "Failed to construct pool of points\n";
    return -1;
  }
  Point *a = (Point *)pool->Allocate();
  Point *b = (Point *)pool->Allocate();
  if (!a || !b) {
    std::cerr << "Out of blocks\n";
    return -2;
  }
  a->x = 1;
  a->y = 2;
  b->x = 3;
  b->y = 4;
  std::cout << "a: ";
  print_point(a);
  std::cout << '\n';
  std::cout << "b: ";
  print_point(b);
  std::cout << '\n';
  if (a == b) {
    std::cerr << "a and b are same\n";
  }

  pool->Free(a);
  pool->Free(b);
  return 0;
}

#include <iostream>

void swap(int *x, int *y) {
  int tmp = *x;
  *x = *y;
  *y = tmp;
}

int main() {
  int x = 3;
  int y = 20;

  std::cout << x << ' ' << y << '\n';

  swap(&x, &y);

  std::cout << x << ' ' << y << '\n';

  return 0;
}

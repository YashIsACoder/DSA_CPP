#include <iostream>
#include <vector>

void insertionSort(std::vector<int> &a, bool reversed) {
  for (int i = 1; i < a.size(); ++i) {
    int key = a[i];

    int j = i - 1;

    int flip = (reversed == true) ? -1 : 1;

    while (j >= 0 && flip * a[j] > flip * key) {
      a[j + 1] = a[j];
      --j;
    }
    a[j + 1] = key;
  }
}

int main() {
  std::vector<int> S = {20, 30, 8, 50};
  insertionSort(S, false);

  for (int s : S)
    std::cout << s << '\n';
  return 0;
}

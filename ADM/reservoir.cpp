#include <iostream>
#include <limits>
#include <random>
#include <sstream>
#include <string>
#include <vector>

std::vector<int> pick(std::vector<int> &S, int k) {
  if (k >= S.size())
    return S;

  std::vector<int> reservoir(S.begin(), S.begin() + k);

  std::random_device rd;
  std::mt19937 gen(rd());

  for (int i = k; i < S.size(); ++i) {
    std::uniform_int_distribution<int> distrib(0, i);
    int j = distrib(gen);

    if (j < k)
      reservoir[j] = S[i];
  }

  return reservoir;
}

int main() {
  std::vector<int> s{};
  int k = 0;
  std::cout << "enter k: ";
  std::cin >> k;

  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

  std::cout << "enter array: ";
  std::string line;
  std::getline(std::cin, line);

  std::istringstream iss(line);
  int num;
  while (iss >> num)
    s.push_back(num);

  auto sample = pick(s, k);
  for (int s : sample) {
    std::cout << s << ' ';
  }
  std::cout << '\n';
  return 0;
}

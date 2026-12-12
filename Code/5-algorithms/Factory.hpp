#pragma once

#include <cmath>
#include <functional>
#include <memory>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

struct Shape {
  virtual ~Shape() = default;
  virtual double area() const = 0;
  virtual std::string name() const = 0;
};

struct Circle : Shape {
  double r_{};
  
  explicit Circle(double r) { if (r <= 0) throw std::invalid_argument("Need positive radii"); r_ = r; }
  double area() const override { return std::acos(-1.0) * r_ * r_; }
  std::string name() const override { return "circle"; }
};

struct Rectangle : Shape {
  double w_{}; double h_{};

  Rectangle(double w, double h) {
    if (w <= 0) throw std::invalid_argument("Need positive width");
    if (h <= 0) throw std::invalid_argument("Need positive height");
    w_ = w; h_ = h;
  }

  double area() const override { return w_ * h_; }

  std::string name() const override { return "rectangle"; }
};

struct Triangle : Shape {
  double a_; double b_; double c_;
  Triangle(double a, double b, double c) {
    if (a <= 0 || b <= 0 || c <= 0 || (a + b <= c || b + c <= a || a + c <=b )) throw std::invalid_argument("Positive outputs and/or triangle inequality needed");
    a_ = a;
    b_ = b;
    c_ = c;
  }
  
  double area() const override {
    double s = (a_ + b_ + c_) / 2.0;
    return std::sqrt(s * (s - a_) * (s - b_) * (s - c_));
  }
  
  std::string name() const override { return "triangle"; }
};

class ShapeFactory {
 public:
  using Creator = std::function<std::unique_ptr<Shape>(const std::vector<double>&)>;
  static std::unique_ptr<Shape> create(const std::string& kind, const std::vector<double>& params) {
    auto& table = registry();
    auto it = table.find(kind);
    if (it == table.end()) throw std::invalid_argument("Shape type not known");
    return it->second(params);
  }
  static void registerKind(const std::string& kind, Creator creator) { registry()[kind] = std::move(creator); }

 private:
  // Helper: the one table of creators shared by every call. A function-local static is built on first use,
  // so the built-in kinds can be part of its initial value.
  static std::unordered_map<std::string, Creator>& registry() {
    static std::unordered_map<std::string, Creator> table = {
        { "circle", [](const std::vector<double>& p) -> std::unique_ptr<Shape> {
            if (p.size() != 1) throw std::invalid_argument("Circle requires exactly 1 parameter");
            return std::make_unique<Circle>(p[0]);
        }},
        { "rectangle", [](const std::vector<double>& p) -> std::unique_ptr<Shape> {
            if (p.size() != 2) throw std::invalid_argument("Rectangle requires exactly 2 parameters");
            return std::make_unique<Rectangle>(p[0], p[1]);
        }},
        { "triangle", [](const std::vector<double>& p) -> std::unique_ptr<Shape> {
            if (p.size() != 3) throw std::invalid_argument("Triangle requires exactly 3 parameters");
            return std::make_unique<Triangle>(p[0], p[1], p[2]);
        }}
    };
    return table;
  }
};

#include "academy_test.hpp"
#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include "Factory.hpp"

static bool near(double a, double b) { return std::fabs(a - b) < 1e-9 * std::max(1.0, std::fabs(b)); }
using P = std::vector<double>;

TEST(circle_area) {
  auto c = ShapeFactory::create("circle", P{2.0});
  CHECK(near(c->area(), 3.14159265358979323846 * 4.0));
  Circle direct(1.0);
  CHECK(near(direct.area(), 3.14159265358979323846));
}

TEST(rectangle_area) {
  auto r = ShapeFactory::create("rectangle", P{3.0, 4.5});
  CHECK(near(r->area(), 13.5));
  Rectangle direct(2.0, 2.0);
  CHECK(near(direct.area(), 4.0));
}

TEST(triangle_area_heron) {
  auto t = ShapeFactory::create("triangle", P{3.0, 4.0, 5.0});
  CHECK(near(t->area(), 6.0));
  auto e = ShapeFactory::create("triangle", P{2.0, 2.0, 2.0});
  CHECK(near(e->area(), std::sqrt(3.0)));
}

TEST(invalid_dimensions_throw) {
  CHECK_THROWS(ShapeFactory::create("circle", P{0.0}), std::invalid_argument);
  CHECK_THROWS(ShapeFactory::create("circle", P{-1.0}), std::invalid_argument);
  CHECK_THROWS(ShapeFactory::create("rectangle", P{3.0, -2.0}), std::invalid_argument);
  CHECK_THROWS(ShapeFactory::create("rectangle", P{0.0, 2.0}), std::invalid_argument);
  CHECK_THROWS(Circle(-3.0), std::invalid_argument);
  CHECK_THROWS(Rectangle(1.0, 0.0), std::invalid_argument);
}

TEST(triangle_inequality_enforced) {
  CHECK_THROWS(ShapeFactory::create("triangle", P{1.0, 2.0, 10.0}), std::invalid_argument);
  CHECK_THROWS(ShapeFactory::create("triangle", P{1.0, 2.0, 3.0}), std::invalid_argument);   // degenerate
  CHECK_THROWS(ShapeFactory::create("triangle", P{3.0, -4.0, 5.0}), std::invalid_argument);
  CHECK_THROWS(Triangle(10.0, 1.0, 1.0), std::invalid_argument);
}

TEST(unknown_kind_and_wrong_arity_throw) {
  CHECK_THROWS(ShapeFactory::create("hexagon", P{1.0}), std::invalid_argument);
  CHECK_THROWS(ShapeFactory::create("", P{}), std::invalid_argument);
  CHECK_THROWS(ShapeFactory::create("Circle", P{1.0}), std::invalid_argument);   // kinds are exact
  CHECK_THROWS(ShapeFactory::create("circle", P{}), std::invalid_argument);
  CHECK_THROWS(ShapeFactory::create("circle", P{1.0, 2.0}), std::invalid_argument);
  CHECK_THROWS(ShapeFactory::create("rectangle", P{1.0}), std::invalid_argument);
  CHECK_THROWS(ShapeFactory::create("triangle", P{3.0, 4.0}), std::invalid_argument);
}

TEST(names) {
  CHECK_EQ(ShapeFactory::create("circle", P{1.0})->name(), std::string("circle"));
  CHECK_EQ(ShapeFactory::create("rectangle", P{1.0, 1.0})->name(), std::string("rectangle"));
  CHECK_EQ(ShapeFactory::create("triangle", P{3.0, 4.0, 5.0})->name(), std::string("triangle"));
}

struct Square : Shape {
  double side;
  explicit Square(double s) : side(s) {}
  double area() const override { return side * side; }
  std::string name() const override { return "square"; }
};

TEST(register_custom_kind) {
  ShapeFactory::registerKind("square", [](const P& p) -> std::unique_ptr<Shape> {
    if (p.size() != 1 || p[0] <= 0) throw std::invalid_argument("square");
    return std::make_unique<Square>(p[0]);
  });
  auto s = ShapeFactory::create("square", P{3.0});
  CHECK(near(s->area(), 9.0));
  CHECK_EQ(s->name(), std::string("square"));
  CHECK_THROWS(ShapeFactory::create("square", P{-1.0}), std::invalid_argument);
  CHECK(near(ShapeFactory::create("circle", P{1.0})->area(), 3.14159265358979323846));   // built-ins survive
}

TEST(register_replaces_existing) {
  ShapeFactory::registerKind("unit", [](const P&) -> std::unique_ptr<Shape> { return std::make_unique<Square>(1.0); });
  CHECK(near(ShapeFactory::create("unit", P{})->area(), 1.0));
  ShapeFactory::registerKind("unit", [](const P&) -> std::unique_ptr<Shape> { return std::make_unique<Square>(2.0); });
  CHECK(near(ShapeFactory::create("unit", P{})->area(), 4.0));
}

static int g_destroyed = 0;
struct Tracked : Shape {
  ~Tracked() { ++g_destroyed; }
  double area() const override { return 0; }
  std::string name() const override { return "tracked"; }
};

TEST(virtual_destructor_runs) {
  ShapeFactory::registerKind("tracked", [](const P&) -> std::unique_ptr<Shape> { return std::make_unique<Tracked>(); });
  CHECK(std::has_virtual_destructor<Shape>::value);
  {
    auto t = ShapeFactory::create("tracked", P{});
    CHECK_EQ(g_destroyed, 0);
  }
  CHECK_EQ(g_destroyed, 1);
}

ACADEMY_MAIN()

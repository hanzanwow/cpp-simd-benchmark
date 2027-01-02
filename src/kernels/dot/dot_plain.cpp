#include "dot.hpp"

namespace VARIANT_NS {
float dot(const float *a, const float *b, std::size_t n) {
  float product{};

  for (auto i{0uz}; i < n; i++)
    product += a[i] * b[i];

  return product;
}
} // namespace VARIANT_NS

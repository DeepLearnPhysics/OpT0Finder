// Compare the two-row lookup to interpolation across the entire radial grid.
#include "PhotonPropagationUtils.h"

#include <cassert>
#include <vector>

int main()
{
  const std::vector<double> x = {0., 1., 3., 6.};
  const std::vector<double> r = {1., 2., 5., 9.};
  const std::vector<std::vector<std::vector<double>>> table = {
    {{0., 2., 3., 5.}, {4., 6., 9., 10.}, {2., 5., 8., 7.}, {8., 1., 2., 3.}},
    {{9., 5., 7., 2.}, {3., 2., 8., 12.}, {0., 4., 1., 5.}, {1., 4., 7., 6.}}
  };

  // Include both endpoints, exact interior knots and out-of-range values.
  for (size_t k = 0; k < table.size(); ++k) {
    for (double u : {-1., 0., 0.25, 1., 2., 3., 5., 6., 7.}) {
      std::vector<double> values;
      for (const auto& row : table[k])
        values.push_back(flashmatch::interpolate(x, row, u, false));

      for (double v : {0., 1., 1.25, 2., 4., 5., 7., 9., 10.}) {
        const double expected = flashmatch::interpolate(r, values, v, false);
        assert(flashmatch::interpolate2(x, r, table, u, v, k) == expected);
      }
    }
  }

  // Preserve the model's legacy upper-edge behavior without extrapolation.
  assert(flashmatch::interpolate2(x, r, table, 7., 10., 0) == 8.);
}

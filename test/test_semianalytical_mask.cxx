// Run with the standalone SBND detector and flash matching configurations.
#include "SemiAnalyticalModel.h"

#include <cassert>
#include <cstdlib>
#include <numeric>
#include <string>
#include <vector>

int main()
{
  using namespace flashmatch;
  const std::string datadir = std::getenv("FMATCH_DATADIR");
  auto& detector = DetectorSpecs::GetME(datadir + "/detector_specs_sbnd.cfg");
  auto cfg = CreateFMParamsFromFile(datadir + "/flashmatch_sbnd.cfg");
  SemiAnalyticalModel model;
  model.Configure(cfg.get<Config_t>("SemiAnalyticalModel"));

  // Alternate drift volumes so reuse of a previous point's light is visible.
  QCluster_t track;
  track.emplace_back(-90., 20., 200., 10000.);
  track.emplace_back(130., -10., 310., 20000.);
  track.emplace_back(-75., 12., 220., 30000.);
  std::vector<int> all(detector.NOpDets());
  std::iota(all.begin(), all.end(), 0);
  model.SetChannelMask(all);
  const auto reference = model.GetEstimate(track);
  assert(reference.TotalPE() > 0.);

  const geoalgo::Point_t point = {-90., 20., 200.};
  std::vector<double> direct, reflected;
  model.detectedDirectVisibilities(direct, point);
  model.detectedReflectedVisibilities(reflected, point);

  // Check the nearest visible point independently with the original vector
  // arithmetic. Cover both drift volumes and channels with no direct light.
  for (double drift : {-1., 1.}) {
    QCluster_t samples;
    samples.emplace_back(drift * 2., -175.,  25., 1000.);
    samples.emplace_back(drift * 60.,   0., 250., 1500.);
    samples.emplace_back(drift * 180., 140., 460., 2000.);
    std::vector<double> nearest(all.size(), 1.e9);
    for (const auto& sample : samples) {
      const geoalgo::Point_t xyz = {sample.x, sample.y, sample.z};
      std::vector<double> visibility;
      model.detectedDirectVisibilities(visibility, xyz);
      for (int ch : all) {
        if (visibility[ch] > 0.) {
          const double distance = (xyz - detector.PMTPosition(ch)).Length();
          if (distance < nearest[ch]) nearest[ch] = distance;
        }
      }
    }
    const auto estimate = model.GetEstimate(samples);
    for (int ch : all) assert(estimate.closest_pds_v[ch] == nearest[ch]);
  }

  // Change the mask on the same model, including an empty selection.
  for (int parity : {0, 1, 2}) {
    std::vector<int> enabled;
    for (int ch : all)
      if (ch % 2 == parity) enabled.push_back(ch);

    model.SetChannelMask(enabled);
    const auto masked = model.GetEstimate(track);
    for (int ch : all) {
      const bool active = ch % 2 == parity;
      assert(masked.pe_v[ch] == (active ? reference.pe_v[ch] : 0.));
      assert(masked.closest_pds_v[ch] == (active ? reference.closest_pds_v[ch] : 1.e9));
    }

    // The public visibility methods always return all channels.
    std::vector<double> v;
    model.detectedDirectVisibilities(v, point);
    assert(v == direct);
    model.detectedReflectedVisibilities(v, point);
    assert(v == reflected);
  }
}

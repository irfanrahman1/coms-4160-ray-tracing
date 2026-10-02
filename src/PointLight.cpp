#include "PointLight.h"

void PointLight::direction(
  const Eigen::Vector3d & q, Eigen::Vector3d & d, double & max_t) const
{
  ////////////////////////////////////////////////////////////////////////////
  // Add your code here:
  Eigen::Vector3d to_light = p - q;
  double distance = to_light.norm();

  d = to_light / distance;
  max_t = distance;
  ////////////////////////////////////////////////////////////////////////////
}

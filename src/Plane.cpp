#include "Plane.h"
#include "Ray.h"

bool Plane::intersect(
  const Ray & ray, const double min_t, double & t, Eigen::Vector3d & n) const
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code here:
  Eigen::Vector3d e = ray.origin;
  Eigen::Vector3d d = ray.direction;

  double bottom = normal.dot(d);

  if(bottom == 0) {
      return false;
  }

  double top = normal.dot(point - e);
  double answer_t = top / bottom;

  if(answer_t < min_t) {
      return false;
  }

  t = answer_t;
  n = normal / normal.norm();
  return true;
  ////////////////////////////////////////////////////////////////////////////
}


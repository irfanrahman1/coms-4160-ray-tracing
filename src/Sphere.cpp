#include "Sphere.h"
#include "Ray.h"
bool Sphere::intersect(
  const Ray & ray, const double min_t, double & t, Eigen::Vector3d & n) const
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code here:
  Eigen::Vector3d e = ray.origin;
  Eigen::Vector3d d = ray.direction;
  Eigen::Vector3d e_minus_c = e - center;

  double a = d.dot(d);
  double b = 2.0 * d.dot(e_minus_c);
  double c = e_minus_c.dot(e_minus_c) - radius * radius;

  double discriminant = b * b - 4.0 * a * c;

  if(discriminant < 0) {
      return false;
  }

  double t1 = (-b - sqrt(discriminant)) / (2.0 * a);
  double t2 = (-b + sqrt(discriminant)) / (2.0 * a);

  if(t1 >= min_t) {
      t = t1;
  }
  else if(t2 >= min_t) {
      t = t2;
  }
  else {
      return false;
  }

  Eigen::Vector3d p = e + t * d;
  n = (p - center) / radius;

  return true;
  ////////////////////////////////////////////////////////////////////////////
}


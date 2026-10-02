#include "TriangleSoup.h"
#include "Ray.h"
// Hint
#include "first_hit.h"

bool TriangleSoup::intersect(
  const Ray & ray, const double min_t, double & t, Eigen::Vector3d & n) const
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code here:
  int which_triangle;

  bool did_hit = first_hit(ray, min_t, triangles, which_triangle, t, n);

  return did_hit;
  ////////////////////////////////////////////////////////////////////////////
}




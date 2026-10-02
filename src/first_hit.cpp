#include "first_hit.h"

bool first_hit(
  const Ray & ray, 
  const double min_t,
  const std::vector< std::shared_ptr<Object> > & objects,
  int & hit_id, 
  double & t,
  Eigen::Vector3d & n)
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code here:
  bool hit_something = false;

  for(int k = 0; k < (int)objects.size(); k++) {
      double current_t;
      Eigen::Vector3d current_n;
      bool did_hit = objects[k]->intersect(ray, min_t, current_t, current_n);

      if(did_hit) {
          if(!hit_something || current_t < t) {
              hit_something = true;
              t = current_t;
              n = current_n;
              hit_id = k;
          }
      }
  }

  return hit_something;
  ////////////////////////////////////////////////////////////////////////////
}


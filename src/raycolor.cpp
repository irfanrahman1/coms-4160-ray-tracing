#include "raycolor.h"
#include "first_hit.h"
#include "blinn_phong_shading.h"
#include "reflect.h"

bool raycolor(
  const Ray & ray, 
  const double min_t,
  const std::vector< std::shared_ptr<Object> > & objects,
  const std::vector< std::shared_ptr<Light> > & lights,
  const int num_recursive_calls,
  Eigen::Vector3d & rgb)
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code here:
  rgb = Eigen::Vector3d(0,0,0);

  int hit_id;
  double t;
  Eigen::Vector3d n;
  bool hit_something = first_hit(ray, min_t, objects, hit_id, t, n);

  if(!hit_something) {
      return false;
  }

  rgb = blinn_phong_shading(ray, hit_id, t, n, objects, lights);

  int max_recursive_calls = 10;
  if(num_recursive_calls < max_recursive_calls) {
      Eigen::Vector3d p = ray.origin + t * ray.direction;
      Eigen::Vector3d in = ray.direction / ray.direction.norm();

      Ray mirror_ray;
      mirror_ray.origin = p;
      mirror_ray.direction = reflect(in, n);

      Eigen::Vector3d mirror_color;
      bool mirror_hit = raycolor(mirror_ray, 0.000001, objects, lights, num_recursive_calls + 1, mirror_color);

      if(mirror_hit) {
          Eigen::Vector3d km = objects[hit_id]->material->km;
          Eigen::Vector3d km_times_mirror = (km.array() * mirror_color.array()).matrix();
          rgb = rgb + km_times_mirror;
      }
  }

  return true;
  ////////////////////////////////////////////////////////////////////////////
}

#include "blinn_phong_shading.h"
// Hint:
#include "first_hit.h"
#include <iostream>
#include <cmath>

Eigen::Vector3d blinn_phong_shading(
  const Ray & ray,
  const int & hit_id, 
  const double & t,
  const Eigen::Vector3d & n,
  const std::vector< std::shared_ptr<Object> > & objects,
  const std::vector<std::shared_ptr<Light> > & lights)
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code here:
  Eigen::Vector3d ka = objects[hit_id]->material->ka;
  Eigen::Vector3d kd = objects[hit_id]->material->kd;
  Eigen::Vector3d ks = objects[hit_id]->material->ks;
  double phong_exponent = objects[hit_id]->material->phong_exponent;

  Eigen::Vector3d p = ray.origin + t * ray.direction;

  Eigen::Vector3d v = -ray.direction / ray.direction.norm();

  double ia = 0.1;
  Eigen::Vector3d color = ia * ka;

  for(int i = 0; i < (int)lights.size(); i++) {
      Eigen::Vector3d l;
      double max_t;
      lights[i]->direction(p, l, max_t);

      Ray shadow_ray;
      shadow_ray.origin = p;
      shadow_ray.direction = l;

      int shadow_id;
      double shadow_t;
      Eigen::Vector3d shadow_n;
      bool hit_something = first_hit(shadow_ray, 0.000001, objects, shadow_id, shadow_t, shadow_n);

      bool in_shadow = false;
      if(hit_something) {
          if(shadow_t < max_t) {
              in_shadow = true;
          }
        }

      if(!in_shadow) {
          Eigen::Vector3d I = lights[i]->I;

          double n_dot_l = n.dot(l);
          if(n_dot_l < 0) {
              n_dot_l = 0;
          }
          Eigen::Vector3d kd_times_I = (kd.array() * I.array()).matrix();
          Eigen::Vector3d diffuse = kd_times_I * n_dot_l;

          Eigen::Vector3d v_plus_l = v + l;
          double n_dot_h = 0;
          if(v_plus_l.norm() > 0) {
              Eigen::Vector3d h = v_plus_l / v_plus_l.norm();
              n_dot_h = n.dot(h);
          }
          if(n_dot_h < 0) {
              n_dot_h = 0;
          }
          Eigen::Vector3d ks_times_I = (ks.array() * I.array()).matrix();
          Eigen::Vector3d specular = ks_times_I * pow(n_dot_h, phong_exponent);

          color = color + diffuse + specular;
      }
  }

  return color;
  ////////////////////////////////////////////////////////////////////////////
}

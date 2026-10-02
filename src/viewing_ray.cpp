#include "viewing_ray.h"

void viewing_ray(
  const Camera & camera,
  const int i,
  const int j,
  const int width,
  const int height,
  Ray & ray)
{
  ////////////////////////////////////////////////////////////////////////////
  // Add your code here
  double pixel_width = camera.width / width;
  double pixel_height = camera.height / height;

  double u = -camera.width / 2.0 + (j + 0.5) * pixel_width;
  double v = camera.height / 2.0 - (i + 0.5) * pixel_height;

  ray.origin = camera.e;
  ray.direction = u * camera.u + v * camera.v - camera.d * camera.w;
  ////////////////////////////////////////////////////////////////////////////
}


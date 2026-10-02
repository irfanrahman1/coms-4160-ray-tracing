#include "Triangle.h"
#include "Ray.h"
#include <Eigen/Dense>

bool Triangle::intersect(
  const Ray & ray, const double min_t, double & t, Eigen::Vector3d & n) const
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code here:
  Eigen::Vector3d A = std::get<0>(corners);
  Eigen::Vector3d B = std::get<1>(corners);
  Eigen::Vector3d C = std::get<2>(corners);

  Eigen::Vector3d AB = B - A;
  Eigen::Vector3d AC = C - A;

  Eigen::Matrix3d M;
  M.col(0) = AB;
  M.col(1) = AC;
  M.col(2) = -ray.direction;

  if(M.determinant() == 0) {
    return false;
  }

  Eigen::Vector3d right_side = ray.origin - A;

  Eigen::Vector3d answer = M.inverse() * right_side;
  double beta = answer(0);
  double gamma = answer(1);
  double answer_t = answer(2);

  if(beta < 0) {
      return false;
  }
  if(gamma < 0) {
      return false;
  }
  if(beta + gamma > 1) {
      return false;
  }

  if(answer_t < min_t) {
      return false;
  }

  t = answer_t;

  n = AB.cross(AC);
  n = n / n.norm();

  return true;
  ////////////////////////////////////////////////////////////////////////////
}



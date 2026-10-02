#include <Eigen/Core>

Eigen::Vector3d reflect(const Eigen::Vector3d & in, const Eigen::Vector3d & n)
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code here:
  double in_dot_n = in.dot(n);

  Eigen::Vector3d out = in - 2.0 * in_dot_n * n;

  return out;
  ////////////////////////////////////////////////////////////////////////////
}

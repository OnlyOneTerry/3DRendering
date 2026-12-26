#include <Eigen/Core>
#include <fcl/geometry/shape/sphere.h>
#include <kdl/frames.hpp>
#include <ompl/base/spaces/RealVectorStateSpace.h>

int main()
{
  const Eigen::Vector3d vector(3.0, 4.0, 0.0);
  const KDL::Frame frame(KDL::Vector(1.0, 2.0, 3.0));
  const fcl::Sphered sphere(1.0);
  const ompl::base::RealVectorStateSpace space(2);
  return vector.norm() == 5.0 && frame.p.x() == 1.0 && sphere.radius == 1.0
      && space.getDimension() == 2 ? 0 : 1;
}

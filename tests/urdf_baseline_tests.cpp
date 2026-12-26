#include "urdfParse/UrdfParser.h"

#include <cmath>
#include <iostream>

namespace {
int failures = 0;
void check(bool condition, const char* description)
{
  if (!condition) {
    std::cerr << "FAIL: " << description << '\n';
    ++failures;
  }
}
}

int main()
{
  const char* xml = R"(<?xml version="1.0"?>
    <robot name="baseline">
      <link name="base"><visual><geometry><mesh filename="package://robot/base.stl"/></geometry></visual></link>
      <link name="arm"/>
      <joint name="hinge" type="revolute">
        <parent link="base"/><child link="arm"/>
        <origin xyz="0 0 1" rpy="0 0 0"/><axis xyz="0 0 1"/>
        <limit lower="-1" upper="1" effort="10" velocity="2"/>
      </joint>
    </robot>)";
  urdf::RobotModel model;
  UrdfParser::getInstance().parseUrdf(xml, model);
  check(model.link_array.size() == 2, "two links parsed");
  if (model.link_array.size() == 2) {
    check(model.link_array[0].name == "base" && model.link_array[1].name == "arm", "link names");
    const auto& visuals = model.link_array[0].visual_array;
    check(visuals.size() == 1, "mesh visual parsed");
    if (visuals.size() == 1) {
      check(visuals[0].geometry.mesh.filename == "package://robot/base.stl", "mesh filename");
      check(visuals[0].geometry.mesh.scaleStr == "1 1 1", "default mesh scale");
    }
  }
  check(model.joint_array.size() == 1, "joint parsed");
  if (model.joint_array.size() == 1) {
    const auto& joint = model.joint_array[0];
    check(joint.name == "hinge" && joint.type == urdf::REVOLUTE, "joint type and name");
    check(joint.parent_link_name == "base" && joint.child_link_name == "arm", "joint links");
    check(joint.axis == "0 0 1" && joint.origin.xyz_str == "0 0 1", "joint axis and origin");
    check(std::abs(joint.limit.lower + 1) < 1e-8 && std::abs(joint.limit.upper - 1) < 1e-8,
          "joint limits");
  }

  urdf::RobotModel invalid;
  UrdfParser::getInstance().parseUrdf("<robot", invalid);
  check(invalid.link_array.empty() && invalid.joint_array.empty(), "malformed XML leaves empty model");
  return failures == 0 ? 0 : 1;
}

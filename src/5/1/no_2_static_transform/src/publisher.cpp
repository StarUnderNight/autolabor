//
// Created by h on 2026/2/4.
//
#include "ros/ros.h"
#include "tf2_ros/static_transform_broadcaster.h"
#include "geometry_msgs/TransformStamped.h"
#include "tf2/LinearMath/Quaternion.h"


int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "");
    ros::init(argc, argv, "publisher");
    tf2_ros::StaticTransformBroadcaster broadcaster;
    // 创建一个坐标转换
    geometry_msgs::TransformStamped ts;

    //  设置头部信息
    ts.header.frame_id = "base_link";
    ts.header.seq = 100;
    ts.header.stamp = ros::Time::now();
    // 设置子坐标系
    ts.child_frame_id = "laser";
    // 设置子坐标系相对于当前坐标系（父坐标系）的偏移
    ts.transform.translation.x = 0.2;
    ts.transform.translation.y = 0.0;
    ts.transform.translation.z = 0.5;

    // 设置四元数，将欧拉角转换成四元数
    tf2::Quaternion qtn;
    qtn.setRPY(0, 0, 0);
    ts.transform.rotation.x = qtn.getX();
    ts.transform.rotation.y = qtn.getY();
    ts.transform.rotation.z = qtn.getZ();
    ts.transform.rotation.w = qtn.getW();

    // 发布消息
    broadcaster.sendTransform(ts);
    ros::spin();



    return 0;
}
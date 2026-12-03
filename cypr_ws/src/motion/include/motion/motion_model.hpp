#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "geometry_msgs/msg/pose.hpp"

class MM : public rclcpp::Node
{
    public:
    MM(); //Constructor
    ~MM(); //Destructor

    //Métodos
    void step_forward ( );

    private:
    //Publishers
    rclcpp::Publisher<geometry_msgs::msg::Pose>::SharedPtr pub_pose;
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr pub_twist;

    //Current pose estimation
    geometry_msgs::msg::Pose estimatedPose;
    geometry_msgs::msg::Twist cmd;
    double vp;
    double w;
    double At;
    int cont;

    //Métodos
    geometry_msgs::msg::Pose pose_composition(geometry_msgs::msg::Pose p1, geometry_msgs::msg::Pose p2);

};
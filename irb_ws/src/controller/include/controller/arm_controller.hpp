#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "std_msgs/msg/float32.hpp"
#include "geometry_msgs/msg/pose.hpp"

class Arm_controller : public rclcpp::Node
{
    public:
    Arm_controller();
    ~Arm_controller();

    void publicar();

    private:
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pub_string;
    rclcpp::Publisher<geometry_msgs::msg::Pose>::SharedPtr pub_pose;

    rclcpp::Subscription<std_msgs::msg::Float32>::SharedPtr sub_laser;
    rclcpp::Subscription<geometry_msgs::msg::Pose>::SharedPtr sub_pose;

    void laser_callback(const std_msgs::msg::Float32::SharedPtr msg);
    void pose_callback(const geometry_msgs::msg::Pose::SharedPtr msg);

    std_msgs::msg::String msg;
    geometry_msgs::msg::Pose recibido;
    std_msgs::msg::Float32 medida;
};
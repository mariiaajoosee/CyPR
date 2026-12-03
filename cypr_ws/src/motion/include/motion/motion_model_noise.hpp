#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "geometry_msgs/msg/pose.hpp"
#include "std_msgs/msg/string.hpp"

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
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pub_array;

    //Current pose estimation
    geometry_msgs::msg::Pose estimatedPose;
    geometry_msgs::msg::Twist cmd;
    std_msgs::msg::String arrayposes;
    

    std::vector<geometry_msgs::msg::Pose> estimatedPose_array;
    
    double vp;
    double w;
    double At;
    int cont;

    //Métodos
    geometry_msgs::msg::Pose pose_composition(geometry_msgs::msg::Pose p1, geometry_msgs::msg::Pose p2);
    geometry_msgs::msg::Pose generate_noise_sample();
    std::string poses_to_json(std::vector<geometry_msgs::msg::Pose> vec_poses);
};
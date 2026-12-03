#include <motion/motion_model.hpp>
#include <cmath>

const double PI = 3.141592;

//Constructor
MM::MM(): Node("motion_model")
{
    pub_pose = this->create_publisher<geometry_msgs::msg::Pose>("/estimated_pose",1);
    pub_twist = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel",1);

    estimatedPose.position.x = 0;
    estimatedPose.position.y = 0;
    estimatedPose.position.z = 0;
    estimatedPose.orientation.x = 0;
    estimatedPose.orientation.y = 0;
    estimatedPose.orientation.z = 0;
    estimatedPose.orientation.w = 0;

    cmd.linear.x = 0;
    cmd.linear.y = 0;
    cmd.linear.z = 0;
    cmd.angular.x = 0;
    cmd.angular.y = 0;
    cmd.angular.z = 0;

    vp = 0.2;
    w = -PI/8;
    At = 0.2;
    cont = 0;

}

//Destructor
MM::~MM()
{

}

geometry_msgs::msg::Pose MM::pose_composition(geometry_msgs::msg::Pose p1, geometry_msgs::msg::Pose p2){
    geometry_msgs::msg::Pose p;
    p.position.x = p1.position.x + p2.position.x*cos(p1.orientation.z) - p2.position.y*sin(p1.orientation.z);
    p.position.y = p1.position.y + p2.position.x*sin(p1.orientation.z) + p2.position.y*cos(p1.orientation.z);
    p.position.z = 0;
    p.orientation.x = 0;
    p.orientation.y = 0;
    p.orientation.z = p1.orientation.z + p2.orientation.z;
    p.orientation.w = 0;
    return p;
}

void MM::step_forward (){

    geometry_msgs::msg::Pose p2;

    if(cont <= 75){

        cmd.linear.x = vp;
        cmd.angular.z = 0;

        p2.position.x = vp * At;
        p2.position.y = 0;
        p2.orientation.z = 0;

        cont++;

    }
    else if (cont > 75 && cont <= 95){

        cmd.linear.x = 0;
        cmd.angular.z = w;

        //p2.position.x = (vp/w)*sin(w*At);
        //p2.position.y = (vp/w)*(1-cos(w*At));

        p2.position.x = 0;
        p2.position.y = 0;
        p2.orientation.z = w*At;

        cont++;

    }
    else{

        cont = 0;
    }
    estimatedPose = pose_composition(estimatedPose,p2);
    pub_pose->publish(estimatedPose); //Este es el que lo hace bien
    pub_twist->publish(cmd); // Este hace mal el cuadradado

}

// ==========MAIN==========
int main (int argc, char * argv[])
{
    //init ROS2 node
    rclcpp::init( argc, argv);

    // Create object from our MotionModel class
    auto node = std::make_shared<MM>();


    // Running at 5Hz
    rclcpp::Rate loop_rate(5.0);
    RCLCPP_INFO(node->get_logger(), "Starting Main Loop...");
    
    while (rclcpp::ok())
    {
        rclcpp::spin_some(node);  // attend subscriptions and srv request
        node->step_forward();  //sen twist to robot and update pose estimation
        loop_rate.sleep();  // sleep till next step time
    }

    rclcpp::shutdown();
    return 0;
}

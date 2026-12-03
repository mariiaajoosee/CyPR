#include <controller/arm_controller.hpp>

using std::placeholders::_1;

Arm_controller::Arm_controller(): Node ("arm_controller")
{
    pub_string = this->create_publisher<std_msgs::msg::String>("/cmd_arm",10);
    pub_pose = this->create_publisher<geometry_msgs::msg::Pose>("/goto",10);

    sub_laser = this->create_subscription<std_msgs::msg::Float32>(
        "/laser_data", 10, std::bind(&Arm_controller::laser_callback, this, _1));
        sub_pose = this->create_subscription<geometry_msgs::msg::Pose>(
        "/currentPose", 10, std::bind(&Arm_controller::pose_callback, this, _1));
}

Arm_controller::~Arm_controller()
{

}

void Arm_controller::laser_callback(const std_msgs::msg::Float32::SharedPtr msg)
{
    medida = *msg;
    //RCLCPP_INFO(this->get_logger(), "Recibo dato laser: %.2f m", msg->data);

}

void Arm_controller::pose_callback(const geometry_msgs::msg::Pose::SharedPtr msg)
{
    recibido = *msg;
    /*RCLCPP_INFO(this->get_logger(), "Pose recibida:");
    RCLCPP_INFO(this->get_logger(), "  Posición -> x: %.2f, y: %.2f, z: %.2f",
                msg->position.x, msg->position.y, msg->position.z);
    RCLCPP_INFO(this->get_logger(), "  Orientación -> x: %.2f, y: %.2f, z: %.2f, w: %.2f",
                msg->orientation.x, msg->orientation.y, msg->orientation.z, msg->orientation.w);
                */
}

void Arm_controller::publicar(){
    system("stty raw");

    char input = getchar();
    switch(input)
    {
        case 'q':
            RCLCPP_INFO(this->get_logger(), "Detected q key\r\n");
            msg.data = "q";
            pub_string->publish(msg);
            break;

        case 'w':
            RCLCPP_INFO(this->get_logger(), "Detected w key\r\n");
            msg.data = "w";
            pub_string->publish(msg);
            break;

        case 'a':
            RCLCPP_INFO(this->get_logger(), "Detected a key\r\n");
            msg.data = "a";
            pub_string->publish(msg);
            break;

        case 's':
            RCLCPP_INFO(this->get_logger(), "Detected s key\r\n");
            msg.data = "s";
            pub_string->publish(msg);
            break;

        case 'z':
            RCLCPP_INFO(this->get_logger(), "Detected z key\r\n");
            msg.data = "z";
            pub_string->publish(msg);
            break;

        case 'x':
            RCLCPP_INFO(this->get_logger(), "Detected x key\r\n");
            msg.data = "x";
            pub_string->publish(msg);
            break;

        case 'h':
            RCLCPP_INFO(this->get_logger(), "Detected h key\r\n");
            msg.data = "h";
            pub_string->publish(msg);
            break;

        case 'p':
            RCLCPP_INFO(this->get_logger(), "Detected p key\r\n");
            msg.data = "p";
            pub_string->publish(msg);
            break;
        
        case 'g':
            RCLCPP_INFO(this->get_logger(), "Detected g key\r\n");
            msg.data = "g";
            pub_string->publish(msg);
            pub_pose->publish(recibido);
            break;
        case 'm':
            RCLCPP_INFO(this->get_logger(), "Detected SPACE = Exit");

            //restore the console
            system("stty cooked");
            break;

        default: 
            RCLCPP_INFO(this->get_logger(), "Tecla no contemplada");


    }
    //RCLCPP_INFO(this->get_logger(), "Dato laser: %.2f m", medida.data);

}


// ==========MAIN==========
int main (int argc, char * argv[])
{
    //init ROS2 node
    rclcpp::init( argc, argv);

    // Create object from our MotionModel class
    auto node = std::make_shared<Arm_controller>();


    // Running at 5Hz
    rclcpp::Rate loop_rate(5.0);
    RCLCPP_INFO(node->get_logger(), "Starting Main Loop...");
    
    while (rclcpp::ok())
    {
        rclcpp::spin_some(node);  // attend subscriptions and srv request
        node->publicar();
        loop_rate.sleep();  // sleep till next step time
    }

    rclcpp::shutdown();
    return 0;
}
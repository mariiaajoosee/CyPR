#include <first_pkg/controller.hpp>


Controller::Controller(): Node ( "controller" )
{
        publisher_ = this->create_publisher<std_msgs::msg::String> ( "/action", 10 );
        count_ = 0;
        

}


Controller::~Controller()
{
        printf("Leaving gently\n");
        
}

void Controller::publish_method()
{
        auto message = std_msgs::msg::String();

        int random= round(4*(float)rand()/(float)RAND_MAX);
        count_++;
        switch (random)
        {
                case 0: message.data = "stop"; break;
                case 1: message.data = "fordwards"; break;
                case 2: message.data = "backwards"; break;
                case 3: message.data = "left"; break;
                case 4: message.data = "right"; break;
        }



        RCLCPP_INFO ( this->get_logger(), "[#%ld] Publishing: '%s' ", count_,message.data.c_str());

        publisher_->publish ( message );
       
}

    
int main ( int argc, char * argv[] )
{
    rclcpp::init ( argc, argv );
    
    //Controller p;
    auto node=std::make_shared<Controller>();
    rclcpp::Rate loop_rate(1);
    
    while (rclcpp::ok())
    {
        node->publish_method();
        loop_rate.sleep();

        
    }
    
    rclcpp::shutdown();
    return 0;
}

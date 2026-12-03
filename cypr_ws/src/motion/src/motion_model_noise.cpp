#include <motion/motion_model_noise.hpp>
#include <cmath>
#include <random>
#include <motion/json.hpp>

using json = nlohmann::json;

const double PI = 3.141592;

//Constructor
MM::MM(): Node("motion_model")
{
    pub_pose = this->create_publisher<geometry_msgs::msg::Pose>("/estimated_pose",1);
    pub_twist = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel",1);
    pub_array = this->create_publisher<std_msgs::msg::String>("/estimated_pose_array",1);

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

    estimatedPose_array.resize(100);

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

geometry_msgs::msg::Pose MM::generate_noise_sample()
{
    // Seed with a real random value, if available
    std::random_device r;
    std::seed_seq seed2{r(), r(), r(), r(), r(), r(), r(), r()};
    std::mt19937 generator(seed2);
    // Noise Covariance_Matriz (only diagonal) [var_x, var_y, var_theta]
    std::vector<double> var_noise = {0.001, 0.001, 0.001};
    // normal_distribution(mean, std_dev)
    std::normal_distribution<> norm_dist_x(0,sqrt(var_noise[0]));
    std::normal_distribution<> norm_dist_y(0,sqrt(var_noise[1]));
    std::normal_distribution<> norm_dist_theta(0,sqrt(var_noise[2]));
    // Create a noise sample and store in a Pose variable
    geometry_msgs::msg::Pose noise_sample;
    noise_sample.position.x = norm_dist_x(generator);
    noise_sample.position.y = norm_dist_y(generator);
    noise_sample.orientation.z = norm_dist_theta(generator);
    return noise_sample;
}

std::string MM::poses_to_json(std::vector<geometry_msgs::msg::Pose> vec_poses)
{
    json json_vector_poses; //creamos objeto tipo JSON (resultado)
    // Por cada pose de nuestro vector
    for (geometry_msgs::msg::Pose value : vec_poses)
    {
        // Transformamos a JSON
        json json_pose;
        json_pose["x"] = value.position.x;
        json_pose["y"] = value.position.y;
        json_pose["phi"] = value.orientation.z;
        // attach JSON value
        json_vector_poses.push_back(json_pose);
    }
    // return
    return json_vector_poses.dump(); // Esto es una cadena de texto!
}

void MM::step_forward (){

    geometry_msgs::msg::Pose p2;
    geometry_msgs::msg::Pose p2_ruidosa;
    geometry_msgs::msg::Pose noise_sample;
    geometry_msgs::msg::Pose estimatedPose_ruido;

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

    for(int i = 0; i<=99; i++)
    {
        //Genero ruido
        noise_sample = generate_noise_sample();

        //Hago la composición del incremento con el ruido
        p2_ruidosa = pose_composition(p2, noise_sample);
        
        //Calculo la pose estimada
        estimatedPose_array[i]=pose_composition(estimatedPose_array[i], p2_ruidosa);
    }

    // APARTADO UNO
    //noise_sample = generate_noise_sample();
    //p2_ruidosa = pose_composition(noise_sample, p2);
    //estimatedPose = pose_composition(estimatedPose,p2);
    //pub_pose->publish(estimatedPose);
    
    std::string poses_string = poses_to_json(estimatedPose_array);

    std_msgs::msg::String msg;
    msg.data = poses_string;
    pub_array->publish(msg);
    pub_twist->publish(cmd);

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
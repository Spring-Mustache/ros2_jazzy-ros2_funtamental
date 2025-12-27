/**
 * @file cpp_minimal_publisher.cpp
 * @brief Demonstrates publishing string messages to a ROS 2 topic.
 *
 * Description: Demonstrates the basics of publishing messages within
 * the ROS 2 framework.
 *
 * The core functionality of this publisher is to repeatedly send out
 * string messages at a fixed frequency.
 *
 * -------
 * Subscription Topics:
 *   None
 * -------
 * Publishing Topics:
 *   String message
 *   /cpp_example_topic - std_msgs/String
 * -------
 * @author Addison Sears-Collins
 * @date November 5, 2024
 */


#include "rclcpp/rclcpp.hpp" // ROS 2 C++ client library
#include "std_msgs/msg/string.hpp" // Standard message type for strings

using namespace std::chrono_literals;
class MinimalCppPublisher : public rclcpp::Node
{
public:
    MinimalCppPublisher() : Node("minimal_cpp_publisher"),count_(0)
    {
        publisher_ = create_publisher<std_msgs::msg::String>
        ("/cpp_example_topic", 10); 
        timer = create_wall_timer(500ms,std::bind(&MinimalCppPublisher::timerCallBack, this));
        RCLCPP_INFO(get_logger(),"Publishing at 2Hz");
    
    }
    void timerCallBack()
    {
        auto message = std_msgs::msg::String();
        message.data = "Hello World " + std::to_string(count_++);
        publisher_->publish(message);

    }

private :
    size_t count_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer;


};
int main(int argc, char * argv[]){

    rclcpp::init(argc,argv);
    
    auto minimal_cpp_publisher_node = std::make_shared<MinimalCppPublisher>();
    rclcpp::spin(minimal_cpp_publisher_node);
    rclcpp::shutdown();
    return 0;
}
#!/bin/bash

# Launch Subscriber and Publisher nodes with cleanup handling
cleanup() {
    echo "restarting ROS 2 daemon to cleanup before shutting down all processes "
    ros2 daemon stop 
    sleep 1
    ros2 daemon start
    echo "Terminating all ROS 2-related processes..."
    kill 0
    exit
}
trap 'cleanup' SIGINT


#Launch the publisher node
ros2 run thanhkaka_example py_minimal_publisher.py &
sleep 2

#Launch the subscriber node
ros2 run thanhkaka_example py_minimal_subscriber.py
wait
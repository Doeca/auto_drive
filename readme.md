Command to run this project:

in Terminal 1:
roscore 


in Terminal 2:
source ./devel/setup.bash
roslaunch lio_ndt front_end.launch


in Terminal 3:
source ./devel/setup.bash
rosbag play --clock --pause data.bag
#include<ros/ros.h>
#include<geometry_msgs/Twist.h>
#include <sensor_msgs/Joy.h>
#include<iostream>
using namespace std;
 
class JoyTeleop
{
public:
    JoyTeleop();
 
private:
    /* data */
    void callback(const sensor_msgs::Joy::ConstPtr& Joy);
    ros::NodeHandle n; //实例化节点
    ros::Subscriber sub ;
    ros::Publisher pub ;
    double vel_linear,vel_angular;//我们控制ucar的速度，是通过这两个变量调整
    int js_angular,js_linear;	//axes[]的键
};
 
JoyTeleop::JoyTeleop()
{   
//我们将这几个变量加上参数，可以在参数服务器方便修改
    n.param("js_linear_",js_linear,1); //默认axes[1]接收速度 
    n.param("js_angular_",js_angular,2);//默认axes[2]接收角度 
    n.param("vel_linear_",vel_linear,0.3);//默认线速度0.5 m/s 
    n.param("vel_angular_",vel_angular,0.7);//默认角速度0.5 单位rad/s
    pub = n.advertise<geometry_msgs::Twist>("/cmd_vel",1);//将速度发给ucar
    sub = n.subscribe<sensor_msgs::Joy>("joy",1,&JoyTeleop::callback,this); //订阅游戏手柄发来的数据

}

void JoyTeleop::callback(const sensor_msgs::Joy::ConstPtr& Joy)
{ 
    geometry_msgs::Twist vel; 
    vel.linear.x =Joy->axes[js_linear]*vel_linear; //将游戏手柄的数据乘以你想要的速度，然后发给ucar
    vel.angular.z =Joy->axes[js_angular]*vel_angular;
    ROS_INFO("linear:%.3lf angular:%.3lf",vel.linear.x,vel.angular.z); 
    pub.publish(vel);
}

int main(int argc,char** argv)
{
 ros::init(argc, argv, "car_js");
 JoyTeleop telelog;
  ros::spin();
 return 0;
}

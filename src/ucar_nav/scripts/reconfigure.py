#!/usr/bin/env python2
# coding=utf-8
from std_msgs.msg import Int8
import dynamic_reconfigure.client
import rosparam
import rospy

def Callback(msg):
        if msg.data==1:
                reconfig_client = dynamic_reconfigure.client.Client( '/move_base/DWAPlannerROS')           
                params = {'max_vel_x':0.8,'acc_lim_x':4.015}
                config = reconfig_client.update_configuration(params)
                print('-- 第二个弯减速')

        elif msg.data==2:
                reconfig_client = dynamic_reconfigure.client.Client( '/move_base/DWAPlannerROS')           
                params = {'acc_lim_x':5.5,'max_vel_x': 1.13,'max_vel_y':0,'min_vel_y':0}
                config = reconfig_client.update_configuration(params)
                print('-- x,y轴方向加速度归还')
	elif msg.data==4:
		reconfig_client = dynamic_reconfigure.client.Client( '/move_base/DWAPlannerROS')           
                params = {'max_vel_y':0.0,'min_vel_y':0.0,'acc_lim_x':4,'max_vel_x': 0.8}
                config = reconfig_client.update_configuration(params)
                print('-- bu gei piao')
        
        elif msg.data==3:
                reconfig_client = dynamic_reconfigure.client.Client( '/move_base/global_costmap')
                params = {'footprint':[[0.085,-0.064],[0.085,0.064],[-0.085,0.064],[-0.085,-0.064]]}
                config = reconfig_client.update_configuration(params)
                print('-- 全局车身尺寸修改成功')

                reconfig_client = dynamic_reconfigure.client.Client( '/move_base/local_costmap')
                params = {'footprint':[[0.085,-0.064],[0.085,0.064],[-0.085,0.064],[-0.085,-0.064]]}
                config = reconfig_client.update_configuration(params)
                print('-- 局部车身尺寸修改成功')

                reconfig_client = dynamic_reconfigure.client.Client( '/move_base/local_costmap/inflation_layer')
                params = {'inflation_radius':0.01}
                config = reconfig_client.update_configuration(params)
                print('-- local_inflation radius')

                reconfig_client = dynamic_reconfigure.client.Client( '/move_base/global_costmap/inflation_layer')
                params = {'inflation_radius':0.01}
                config = reconfig_client.update_configuration(params)
                print('-- global_inflation radius')

                reconfig_client = dynamic_reconfigure.client.Client( '/move_base/DWAPlannerROS')           
                params = {'yaw_goal_tolerance':2,'xy_goal_tolerance': 0.15}
                config = reconfig_client.update_configuration(params)
                print('-- goal_tolerance')
        else:
                print("--fail")

def reconfigure_subscriber():
        rospy.init_node('dynamic_reconfigure')
        rospy.Subscriber("dynamic",Int8,Callback,queue_size=10)
        rospy.spin()

if __name__ == '__main__':
    reconfigure_subscriber()

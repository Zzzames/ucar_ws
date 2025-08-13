#!/usr/bin/env python
import sys, rospy, tf, actionlib
from geometry_msgs.msg import *
from tf.transformations import quaternion_from_euler

if __name__ == '__main__':
  rospy.init_node('initial_localization')
  pub = rospy.Publisher('initialpose', PoseWithCovarianceStamped, queue_size=1)
  p = PoseWithCovarianceStamped()
  p.header.frame_id = "map"
  p.pose.pose.position.x =  0.0520067214966	
  p.pose.pose.position.y = -0.0411013662815
  p.pose.pose.position.z = 0.0

  p.pose.pose.orientation.x =  0.0
  p.pose.pose.orientation.y =  0.0
  p.pose.pose.orientation.z =  -0.18107269318
  p.pose.pose.orientation.w =  0.983469714727
  p.pose.covariance = \
    [ 0.25, 0.0, 0.0, 0.0, 0.0, 0.0,
      0.0, 0.25, 0.0, 0.0, 0.0, 0.0,
      0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
      0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
      0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 
      0.0, 0.0, 0.0, 0.0, 0.0, 0.06853892326654787]
  for t in range(0,5):
    rospy.sleep(1)
    pub.publish(p)
